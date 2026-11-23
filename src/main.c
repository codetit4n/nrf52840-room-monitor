#include "board.h"
#include "timer.h"
#include "twim.h"
#include "uarte.h"
#include "utils.h"

int main(void) {
  init_uarte0();
  init_twim0();
  init_timer0();

  uint8_t cmd[] = {0xF3, 0x2D};
  uint8_t rx_buf[3] = {0};

  uarte_write("READY!\r\n", sizeof("READY!\r\n") - 1);

  while (1) {
    // request status register
    if (i2c_write(SHT31_ADDRESS, cmd, sizeof(cmd)) != 0) {
      uarte_write("ERROR: SHT31 status command failed\r\n",
                  sizeof("ERROR: SHT31 status command failed\r\n") - 1);
      delay_s(10);
      continue;
    }

    // read status register
    if (i2c_read(SHT31_ADDRESS, rx_buf, sizeof(rx_buf)) != 0) {
      uarte_write("ERROR: SHT31 status read failed\r\n",
                  sizeof("ERROR: SHT31 status read failed\r\n") - 1);
      delay_s(10);
      continue;
    }

    // print raw status data
    uarte_write("SHT31 STATUS: ", sizeof("SHT31 STATUS: ") - 1);

    for (uint8_t i = 0; i < sizeof(rx_buf); i++) {
      uint8_t hex[2];

      format_hex8(rx_buf[i], hex);
      uarte_write((const char *)hex, sizeof(hex));

      if (i < sizeof(rx_buf) - 1) {
        uarte_write(" ", 1);
      }
    }

    log_br();
    delay_s(10);
  }
}
