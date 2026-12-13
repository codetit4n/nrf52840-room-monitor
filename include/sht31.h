#pragma once

#define SHT31_DATA_LEN                                                         \
  6u // 2 bytes temperature + 1 byte CRC + 2 bytes humidity + 1 byte CRC

typedef struct {
  float temperature;
  float humidity;
} sht31_data_t;

typedef enum {
  SHT31_OK = 0,
  SHT31_ERROR = -1,
  SHT31_CRC_ERROR = -2,
} sht31_status_t;

sht31_status_t sht31_get_temperature_humidity(sht31_data_t *data);
