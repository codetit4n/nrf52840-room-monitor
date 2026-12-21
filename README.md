# nrf52840-room-monitor

A bare-metal room temperature and humidity monitor built with the nRF52840, SHT31 sensor, and an I²C LCD display. Features handwritten peripheral drivers without relying on an SDK or HAL.

## Physical Setup

<img src="docs/physical-setup.jpeg" alt="nRF52840 room monitor with SHT31 sensor, I²C level shifter, and LCD" width="400">

## Wiring Diagram

![Room monitor wiring diagram](docs/room-monitor-wiring/room-monitor-wiring.svg)

The diagram is a simplified functional schematic. Development board and module support circuitry are omitted, and the PCA9306 represents the external bidirectional I²C level shifter.

**KiCad files:** [Schematic](docs/room-monitor-wiring/room-monitor-wiring.kicad_sch) · [Project](docs/room-monitor-wiring/room-monitor-wiring.kicad_pro)

## Hardware

- [nRF52840 Development Kit](https://www.nordicsemi.com/Products/Development-hardware/nRF52840-DK)
- GY-SHT31-D temperature and humidity sensor
- 1602A LCD with PCF8574 I²C backpack
- 4-channel bidirectional I²C level shifter (3.3 V ↔ 5 V)

## Software

Bare-metal C, register-level TWIM (I²C) with EasyDMA, UARTE logging, TIMER-based delays, SHT31 driver with CRC-8 validation, and HD44780 LCD driver in 4-bit mode.

## Implementation

The nRF52840 communicates with the SHT31 sensor and PCF8574 LCD backpack over I²C. Temperature and relative humidity are measured every 5 seconds, validated using CRC-8, and displayed on the LCD and over UARTE.

The SHT31 driver handles measurement commands, data acquisition, CRC verification, and conversion to temperature (°C) and relative humidity (%RH).

The LCD driver implements 4-bit initialization, commands, and character output through the PCF8574 I²C expander. Sensor measurements continue to be logged over UARTE even if LCD initialization or communication fails.

The project focuses on learning I²C communication and implementing peripheral drivers directly using hardware registers.

### Hardware Connections

The SHT31 and nRF52840 share a 3.3 V I²C bus. The LCD backpack operates at 5 V and communicates through a bidirectional I²C level shifter.

| Signal      | Connection                             |
| ----------- | -------------------------------------- |
| SDA (3.3 V) | DK P0.27, SHT31 SDA, level shifter LV1 |
| SCL (3.3 V) | DK P0.26, SHT31 SCL, level shifter LV2 |
| SDA (5 V)   | Level shifter HV1, LCD SDA             |
| SCL (5 V)   | Level shifter HV2, LCD SCL             |
| 3.3 V       | SHT31 VIN, level shifter LV            |
| 5 V         | LCD VCC, level shifter HV              |
| GND         | Common ground for all components       |

## Progress

Development milestones and implementation status are tracked in [PROGRESS.md](./PROGRESS.md).

## Commands

**Clean**

```sh
make clean
```

**Recover**

```sh
nrfutil device recover
```

**Flash**

```sh
nrfutil device program --firmware build/room-monitor.hex --options chip_erase_mode=ERASE_ALL,verify=VERIFY_READ,reset=RESET_SYSTEM
```

**UARTE Output**

```sh
minicom -D /dev/ttyACM0 -b 1000000
```
