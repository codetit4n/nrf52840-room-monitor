#include "twim.h"
#include "board.h"
#include "gpio.h"
#include "timer.h"
#include "uarte.h"
#include "utils.h"

#define I2C_TIMEOUT_TICKS 10000000u // 10 seconds at 1 MHz

#define TWIM_SHORT_LASTTX_STOP (1u << 9)
#define TWIM_SHORT_LASTRX_STOP (1u << 12)

void init_twim0(void) {
  // interrupts not needed in the project
  TWIM0_INTENCLR = 0xFFFFFFFF; // disable all interrupts

  // disable TWIM0 before configuring
  TWIM0_ENABLE = 0;

  // configure pins
  set_pin_i2c(I2C_SCL_PIN);

  // Format: PIN[4:0] | PORT(bit5) | CONNECT(bit31)
  TWIM0_PSEL_SCL = (I2C_SCL_PIN << 0) // PIN
                   | (0 << 5)         // PORT
                   | (0 << 31);       // CONNECT = connected

  set_pin_i2c(I2C_SDA_PIN);

  TWIM0_PSEL_SDA = (I2C_SDA_PIN << 0) // PIN
                   | (0 << 5)         // PORT
                   | (0 << 31);       // CONNECT = connected

  // set frequency to 100 kHz
  TWIM0_FREQUENCY = 0x01980000;

  // disable hardware shortcuts
  TWIM0_SHORTS = 0;

  // clear RX and TX buffers
  TWIM0_RXD_PTR = 0;
  TWIM0_RXD_MAXCNT = 0;
  TWIM0_TXD_PTR = 0;
  TWIM0_TXD_MAXCNT = 0;

  // clear events and errors
  TWIM0_EVENTS_STOPPED = 0;
  TWIM0_EVENTS_ERROR = 0;
  TWIM0_EVENTS_SUSPENDED = 0;
  TWIM0_EVENTS_RXSTARTED = 0;
  TWIM0_EVENTS_TXSTARTED = 0;
  TWIM0_EVENTS_LASTRX = 0;
  TWIM0_EVENTS_LASTTX = 0;

  TWIM0_ERRORSRC = TWIM_ALL_ERRORS;

  // enable TWIM0
  TWIM0_ENABLE = 6;
}

void recover_twim0(void) {
  uarte_write("INFO: Recovering TWIM0 peripheral\r\n",
              sizeof("INFO: Recovering TWIM0 peripheral\r\n") - 1);
  // disable TWIM and stop further EasyDMA activity
  TWIM0_ENABLE = 0;

  // reinitialize peripheral
  init_twim0();
}

int i2c_read(uint8_t addr, uint8_t *rx_buf, size_t rx_len) {

  if (rx_len == 0 || rx_len > 0xFFFFu) {
    uarte_write("ERROR: i2c_read() invalid length\r\n",
                sizeof("ERROR: i2c_read() invalid length\r\n") - 1);
    return -1;
  }

  if (rx_buf == NULL) {
    uarte_write("ERROR: i2c_read() buffer is NULL\r\n",
                sizeof("ERROR: i2c_read() buffer is NULL\r\n") - 1);
    return -1;
  }

  TWIM0_ADDRESS = addr;
  TWIM0_RXD_PTR = (uintptr_t)rx_buf;
  TWIM0_RXD_MAXCNT = (uint32_t)rx_len;

  // automatically trigger STOP on LASTRX
  TWIM0_SHORTS = TWIM_SHORT_LASTRX_STOP;

  // clear previous events and errors
  TWIM0_EVENTS_STOPPED = 0;
  TWIM0_EVENTS_ERROR = 0;
  TWIM0_EVENTS_RXSTARTED = 0;
  TWIM0_EVENTS_LASTRX = 0;
  TWIM0_ERRORSRC = TWIM_ALL_ERRORS;

  start_timer();
  uint32_t start_tick = read_ctr();

  // start reception
  TWIM0_TASKS_STARTRX = 1;

  int result = 0;

  // wait for the final byte to start
  while (!TWIM0_EVENTS_LASTRX) {
    if (TWIM0_EVENTS_ERROR) {
      result = -1;
      break;
    }

    if ((uint32_t)(read_ctr() - start_tick) >= I2C_TIMEOUT_TICKS) {
      result = -2;
      break;
    }
  }

  // request STOP only on error or timeout
  if (result != 0) {
    TWIM0_TASKS_STOP = 1;
  }

  start_tick = read_ctr();

  // wait for transaction completion
  while (!TWIM0_EVENTS_STOPPED) {
    if ((uint32_t)(read_ctr() - start_tick) >= I2C_TIMEOUT_TICKS) {
      stop_timer();

      uarte_write("ERROR: i2c_read() timeout waiting for STOPPED\r\n",
                  sizeof("ERROR: i2c_read() timeout waiting for STOPPED\r\n") -
                      1);

      recover_twim0();
      return -3;
    }
  }

  stop_timer();

  // check for transfer errors
  if (result == -1 || TWIM0_EVENTS_ERROR || TWIM0_ERRORSRC != 0) {
    uint32_t errors = TWIM0_ERRORSRC;
    TWIM0_ERRORSRC = TWIM_ALL_ERRORS;

    if (errors & TWIM_ERROR_OVERRUN) {
      uarte_write("ERROR: i2c_read() OVERRUN\r\n",
                  sizeof("ERROR: i2c_read() OVERRUN\r\n") - 1);
    }

    if (errors & TWIM_ERROR_ANACK) {
      uarte_write("ERROR: i2c_read() ANACK\r\n",
                  sizeof("ERROR: i2c_read() ANACK\r\n") - 1);
    }

    if (errors & TWIM_ERROR_DNACK) {
      uarte_write("ERROR: i2c_read() DNACK\r\n",
                  sizeof("ERROR: i2c_read() DNACK\r\n") - 1);
    }

    if (errors == 0) {
      uarte_write("ERROR: i2c_read() TWIM transfer error\r\n",
                  sizeof("ERROR: i2c_read() TWIM transfer error\r\n") - 1);
    }

    return -1;
  }

  if (result == -2) {
    uarte_write("ERROR: i2c_read() timeout waiting for LASTRX\r\n",
                sizeof("ERROR: i2c_read() timeout waiting for LASTRX\r\n") - 1);
    return -2;
  }

  // verify received byte count
  if (TWIM0_RXD_AMOUNT != rx_len) {
    uarte_write("ERROR: i2c_read() received length mismatch\r\n",
                sizeof("ERROR: i2c_read() received length mismatch\r\n") - 1);
    return -1;
  }

  return 0;
}

int i2c_write(uint8_t addr, uint8_t *tx_buf, size_t tx_len) {

  if (tx_len == 0 || tx_len > 0xFFFFu) {
    uarte_write("ERROR: i2c_write() invalid length\r\n",
                sizeof("ERROR: i2c_write() invalid length\r\n") - 1);
    return -1;
  }

  if (tx_buf == NULL) {
    uarte_write("ERROR: i2c_write() buffer is NULL\r\n",
                sizeof("ERROR: i2c_write() buffer is NULL\r\n") - 1);
    return -1;
  }

  TWIM0_ADDRESS = addr;
  TWIM0_TXD_PTR = (uintptr_t)tx_buf;
  TWIM0_TXD_MAXCNT = (uint32_t)tx_len;

  // automatically trigger STOP on LASTTX
  TWIM0_SHORTS = TWIM_SHORT_LASTTX_STOP;

  // clear previous events and errors
  TWIM0_EVENTS_STOPPED = 0;
  TWIM0_EVENTS_ERROR = 0;
  TWIM0_EVENTS_TXSTARTED = 0;
  TWIM0_EVENTS_LASTTX = 0;
  TWIM0_ERRORSRC = TWIM_ALL_ERRORS;

  start_timer();
  uint32_t start_tick = read_ctr();

  // start transmission
  TWIM0_TASKS_STARTTX = 1;

  int result = 0;

  // wait for the final byte to start transmitting
  while (!TWIM0_EVENTS_LASTTX) {
    if (TWIM0_EVENTS_ERROR) {
      result = -1;
      break;
    }

    if ((uint32_t)(read_ctr() - start_tick) >= I2C_TIMEOUT_TICKS) {
      result = -2;
      break;
    }
  }

  // request STOP only on error or timeout
  if (result != 0) {
    TWIM0_TASKS_STOP = 1;
  }

  start_tick = read_ctr();

  // wait for transaction completion
  while (!TWIM0_EVENTS_STOPPED) {
    if ((uint32_t)(read_ctr() - start_tick) >= I2C_TIMEOUT_TICKS) {
      stop_timer();

      uarte_write("ERROR: i2c_write() timeout waiting for STOPPED\r\n",
                  sizeof("ERROR: i2c_write() timeout waiting for STOPPED\r\n") -
                      1);

      recover_twim0();
      return -3;
    }
  }

  stop_timer();

  // check for transfer errors
  if (result == -1 || TWIM0_EVENTS_ERROR || TWIM0_ERRORSRC != 0) {
    uint32_t errors = TWIM0_ERRORSRC;
    TWIM0_ERRORSRC = TWIM_ALL_ERRORS;

    if (errors & TWIM_ERROR_OVERRUN) {
      uarte_write("ERROR: i2c_write() OVERRUN\r\n",
                  sizeof("ERROR: i2c_write() OVERRUN\r\n") - 1);
    }

    if (errors & TWIM_ERROR_ANACK) {
      uarte_write("ERROR: i2c_write() ANACK\r\n",
                  sizeof("ERROR: i2c_write() ANACK\r\n") - 1);
    }

    if (errors & TWIM_ERROR_DNACK) {
      uarte_write("ERROR: i2c_write() DNACK\r\n",
                  sizeof("ERROR: i2c_write() DNACK\r\n") - 1);
    }

    if (errors == 0) {
      uarte_write("ERROR: i2c_write() TWIM transfer error\r\n",
                  sizeof("ERROR: i2c_write() TWIM transfer error\r\n") - 1);
    }

    return -1;
  }

  if (result == -2) {
    uarte_write("ERROR: i2c_write() timeout waiting for LASTTX\r\n",
                sizeof("ERROR: i2c_write() timeout waiting for LASTTX\r\n") -
                    1);
    return -2;
  }

  // verify transmitted byte count
  if (TWIM0_TXD_AMOUNT != tx_len) {
    uarte_write("ERROR: i2c_write() transmitted length mismatch\r\n",
                sizeof("ERROR: i2c_write() transmitted length mismatch\r\n") -
                    1);
    return -1;
  }

  return 0;
}
