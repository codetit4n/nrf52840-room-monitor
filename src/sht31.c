#include "sht31.h"
#include "board.h"
#include "twim.h"
#include "uarte.h"
#include "utils.h"

static uint8_t sht31_crc8(const uint8_t *data, size_t len) {
  uint8_t crc = 0xFF;

  for (size_t i = 0; i < len; i++) {
    crc ^= data[i];

    for (uint8_t j = 0; j < 8; j++) {
      if (crc & 0x80) {
        crc = (crc << 1) ^ 0x31;
      } else {
        crc <<= 1;
      }
    }
  }

  return crc;
}

static int sht31_read_raw(uint8_t *rx_buf) {
  uint8_t cmd[] = {0x24, 0x00};
  // request measurement
  int result = i2c_write(SHT31_ADDRESS, cmd, sizeof(cmd));

  if (result != 0) {
    uarte_write("ERROR: SHT31 write failed\r\n",
                sizeof("ERROR: SHT31 write failed\r\n") - 1);
    delay_us(100000);
    return -1;
  }

  // wait for measurement to complete
  delay_us(20000); // 20ms

  // read measurement data
  result = i2c_read(SHT31_ADDRESS, rx_buf, SHT31_DATA_LEN);

  if (result != 0) {
    uarte_write("ERROR: SHT31 read failed\r\n",
                sizeof("ERROR: SHT31 read failed\r\n") - 1);
    delay_us(100000);
    return -1;
  }

  return 0;
}

sht31_status_t sht31_get_temperature_humidity(sht31_data_t *data) {

  uint8_t rx_buf[SHT31_DATA_LEN] = {0};
  int result = sht31_read_raw(rx_buf);

  if (result != 0) {
    return SHT31_ERROR;
  }

  // check CRC for temperature
  if (sht31_crc8(rx_buf, 2) != rx_buf[2]) {
    uarte_write("ERROR: SHT31 temperature CRC mismatch\r\n",
                sizeof("ERROR: SHT31 temperature CRC mismatch\r\n") - 1);
    return SHT31_CRC_ERROR;
  }

  // check CRC for humidity
  if (sht31_crc8(rx_buf + 3, 2) != rx_buf[5]) {
    uarte_write("ERROR: SHT31 humidity CRC mismatch\r\n",
                sizeof("ERROR: SHT31 humidity CRC mismatch\r\n") - 1);
    return SHT31_CRC_ERROR;
  }

  // convert raw data to temperature and humidity
  uint16_t raw_temp = (rx_buf[0] << 8) | rx_buf[1];
  uint16_t raw_hum = (rx_buf[3] << 8) | rx_buf[4];

  data->temperature = -45.0f + 175.0f * ((float)raw_temp / 65535.0f);
  data->humidity = 100.0f * ((float)raw_hum / 65535.0f);

  return SHT31_OK;
}
