#include "lcd.h"
#include "sht31.h"
#include "timer.h"
#include "twim.h"
#include "uarte.h"
#include "utils.h"

// Format a measurement into a 16-character LCD line.
static void format_lcd_line(char line[17], const char *label, float value,
                            char unit) {
  uint8_t pos = 0;

  // Fill the entire line with spaces.
  for (uint8_t i = 0; i < 16; i++) {
    line[i] = ' ';
  }
  line[16] = '\0';

  while (*label != '\0') {
    line[pos++] = *label++;
  }

  // Handle negative temperatures.
  if (value < 0.0f) {
    line[pos++] = '-';
    value = -value;
  }

  // Convert to hundredths, rounded.
  uint32_t scaled = (uint32_t)(value * 100.0f + 0.5f);

  uint8_t digits[10];
  uint8_t len = format_u32(scaled / 100, digits);

  for (uint8_t i = 0; i < len; i++) {
    line[pos++] = (char)digits[i];
  }

  line[pos++] = '.';
  line[pos++] = '0' + ((scaled % 100) / 10);
  line[pos++] = '0' + (scaled % 10);
  line[pos++] = ' ';
  line[pos++] = unit;
}

int main(void) {
  init_uarte0();
  init_timer0();
  init_twim0();

  uarte_write("\nREADY!\r\n", sizeof("READY!\r\n") - 1);

  if (lcd_init() != 0) {
    uarte_write("ERROR: LCD initialization failed\r\n",
                sizeof("ERROR: LCD initialization failed\r\n") - 1);

    while (1) {
      delay_s(5);
    }
  }

  sht31_data_t data = {0};

  char temp_line[17];
  char hum_line[17];

  while (1) {
    log_br();
    uarte_write("READING DATA\r\n", sizeof("READING DATA\r\n") - 1);

    sht31_status_t st = sht31_get_temperature_humidity(&data);

    if (st == SHT31_OK) {
      format_lcd_line(temp_line, "Temp: ", data.temperature, 'C');
      format_lcd_line(hum_line, "Hum : ", data.humidity, '%');

      // Log temperature and humidity over UARTE
      uarte_write(temp_line, 16);
      log_br();
      uarte_write(hum_line, 16);
      log_br();

      // Update LCD
      if (lcd_first_line() != 0 || lcd_write_string(temp_line) != 0 ||
          lcd_next_line() != 0 || lcd_write_string(hum_line) != 0) {
        uarte_write("ERROR: LCD write failed\r\n",
                    sizeof("ERROR: LCD write failed\r\n") - 1);
      }
    } else {
      if (lcd_first_line() == 0) {
        lcd_write_string("Sensor error    ");
      }

      uarte_write("ERROR: SHT31 measurement failed\r\n",
                  sizeof("ERROR: SHT31 measurement failed\r\n") - 1);
    }

    delay_s(5);
  }
}
