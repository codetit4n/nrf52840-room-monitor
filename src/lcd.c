#include "lcd.h"
#include "twim.h"
#include "utils.h"

static int lcd_write_nibble(uint8_t nibble, uint8_t rs) {
  uint8_t value = ((nibble & 0x0F) << 4) | LCD_BACKLIGHT;

  if (rs) {
    value |= LCD_RS;
  }

  // Enable LOW
  if (i2c_write(LCD_ADDRESS, &value, 1) != 0) {
    return -1;
  }

  // Enable HIGH
  uint8_t enabled = value | LCD_EN;

  if (i2c_write(LCD_ADDRESS, &enabled, 1) != 0) {
    return -1;
  }

  delay_us(1);

  // Enable LOW: LCD latches the nibble
  if (i2c_write(LCD_ADDRESS, &value, 1) != 0) {
    return -1;
  }

  delay_us(50);

  return 0;
}

static int lcd_send_byte(uint8_t value, uint8_t rs) {
  // Send upper nibble first
  if (lcd_write_nibble(value >> 4, rs) != 0) {
    return -1;
  }

  // Send lower nibble
  if (lcd_write_nibble(value & 0x0F, rs) != 0) {
    return -1;
  }

  return 0;
}

int lcd_init(void) {
  // Wait for LCD power to stabilize
  delay_us(50000); // 50 ms

  // Initialize controller in 8-bit mode first
  if (lcd_write_nibble(0x03, 0) != 0) {
    return -1;
  }
  delay_us(5000); // 5 ms

  if (lcd_write_nibble(0x03, 0) != 0) {
    return -1;
  }
  delay_us(200);

  if (lcd_write_nibble(0x03, 0) != 0) {
    return -1;
  }
  delay_us(200);

  // Switch to 4-bit mode
  if (lcd_write_nibble(0x02, 0) != 0) {
    return -1;
  }
  delay_us(200);

  // Function set: 4-bit, 2 lines, 5x8 font
  if (lcd_send_byte(0x28, 0) != 0) {
    return -1;
  }
  delay_us(50);

  // Display OFF
  if (lcd_send_byte(0x08, 0) != 0) {
    return -1;
  }
  delay_us(50);

  // Clear display
  if (lcd_send_byte(0x01, 0) != 0) {
    return -1;
  }
  delay_us(2000);

  // Entry mode: cursor increments, no display shift
  if (lcd_send_byte(0x06, 0) != 0) {
    return -1;
  }
  delay_us(50);

  // Display ON, cursor OFF, blink OFF
  if (lcd_send_byte(0x0C, 0) != 0) {
    return -1;
  }
  delay_us(50);

  return 0;
}

int lcd_write_string(const char *str) {
  if (str == NULL) {
    return -1;
  }

  while (*str != '\0') {
    // RS = 1: character data
    if (lcd_send_byte((uint8_t)*str, 1) != 0) {
      return -1;
    }

    str++;
  }

  return 0;
}

int lcd_next_line(void) { return lcd_send_byte(0xC0, 0); }

int lcd_first_line(void) { return lcd_send_byte(0x80, 0); }
