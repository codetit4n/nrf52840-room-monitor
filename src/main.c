#include "lcd.h"
#include "sht31.h"
#include "timer.h"
#include "twim.h"
#include "uarte.h"
#include "utils.h"

int main(void) {
  init_uarte0();
  init_timer0();
  init_twim0();

  uarte_write("READY!\r\n", sizeof("READY!\r\n") - 1);

  // LCD initialization failure must not stop sensor readings.
  uint8_t lcd_available = (lcd_init() == 0);

  if (lcd_available) {
    uarte_write("LCD initialized successfully\r\n",
                sizeof("LCD initialized successfully\r\n") - 1);
  } else {
    uarte_write("WARNING: LCD unavailable, UARTE logging enabled\r\n",
                sizeof("WARNING: LCD unavailable, UARTE logging enabled\r\n") -
                    1);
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

      // Always print measurements to UARTE.
      uarte_write(temp_line, 16);
      log_br();

      uarte_write(hum_line, 16);
      log_br();

      // Update LCD only when available.
      if (lcd_available) {
        if (lcd_first_line() != 0 || lcd_write_string(temp_line) != 0 ||
            lcd_next_line() != 0 || lcd_write_string(hum_line) != 0) {

          uarte_write("ERROR: LCD write failed\r\n",
                      sizeof("ERROR: LCD write failed\r\n") - 1);

          lcd_available = 0;
        }
      }
    } else {
      uarte_write("ERROR: SHT31 measurement failed\r\n",
                  sizeof("ERROR: SHT31 measurement failed\r\n") - 1);

      if (lcd_available) {
        if (lcd_first_line() != 0 ||
            lcd_write_string("Sensor error    ") != 0) {
          lcd_available = 0;
        }
      }
    }

    delay_s(5);
  }
}
