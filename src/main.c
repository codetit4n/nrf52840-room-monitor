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
  sht31_data_t data = {0};

  while (1) {
    log_br();
    uarte_write("READING DATA\r\n", sizeof("READING DATA\r\n") - 1);
    sht31_status_t st = sht31_get_temperature_humidity(&data);

    if (st == SHT31_OK) {
      uint32_t temp = (uint32_t)(data.temperature * 100);
      uint32_t hum = (uint32_t)(data.humidity * 100);

      uint8_t temp_str[10];
      uint8_t hum_str[10];

      uint8_t temp_len = format_u32(temp / 100, temp_str);
      uint8_t hum_len = format_u32(hum / 100, hum_str);

      uint8_t temp_frac[2] = {'0' + (temp % 100) / 10, '0' + (temp % 10)};

      uint8_t hum_frac[2] = {'0' + (hum % 100) / 10, '0' + (hum % 10)};

      uarte_write("Temperature: ", sizeof("Temperature: ") - 1);
      uarte_write((char *)temp_str, temp_len);
      uarte_write(".", 1);
      uarte_write((char *)temp_frac, 2);
      uarte_write(" C\r\n", sizeof(" C\r\n") - 1);

      uarte_write("Humidity: ", sizeof("Humidity: ") - 1);
      uarte_write((char *)hum_str, hum_len);
      uarte_write(".", 1);
      uarte_write((char *)hum_frac, 2);
      uarte_write(" %\r\n", sizeof(" %\r\n") - 1);
    }

    delay_s(5);
  }
}
