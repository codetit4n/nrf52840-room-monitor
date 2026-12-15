# nrf52840-room-monitor

> [!WARNING]
> Work in progress! The functional prototype is complete, but the I²C level shifting and standalone battery-powered hardware are still being finalized.

A bare-metal room temperature and humidity monitor built with the nRF52840, SHT31 sensor, and an I²C LCD display. Features handwritten peripheral drivers without relying on an SDK or HAL.

## Current Demo

**Physical Setup**

<img src="docs/physical-setup.jpeg" alt="nRF52840 room monitor physical setup" width="400">

**LCD Output**

Temperature and humidity displayed on the 1602A LCD, updated every 5 seconds.

<img src="docs/lcd-demo.jpeg" alt="Temperature and humidity displayed on LCD" width="400">

**UARTE Output**

SHT31 temperature and humidity readings with CRC-8 validation.

<img src="docs/uarte-demo.gif" alt="SHT31 temperature and humidity readings over UARTE" width="400">

## Hardware

- [nRF52840 Development Kit](https://www.nordicsemi.com/Products/Development-hardware/nRF52840-DK)
- GY-SHT31-D temperature and humidity sensor
- 1602A LCD with PCF8574 I²C backpack
- TXS0108E bidirectional level shifter (under investigation)

## Software

Bare-metal C, register-level TWIM (I²C) with EasyDMA, UARTE logging, TIMER-based delays, SHT31 driver with CRC-8 validation, and HD44780 LCD driver in 4-bit mode.

## Implementation

The nRF52840 communicates with the SHT31 sensor and PCF8574 LCD backpack over I²C. Temperature and relative humidity are measured every 5 seconds, validated using CRC-8, and displayed on the LCD and over UARTE.

The LCD driver supports 4-bit initialization and character output through the PCF8574 I²C expander.

The project focuses on learning I²C communication and implementing peripheral drivers directly using hardware registers.

### Hardware Note

The TXS0108E level shifter did not reliably communicate with the LCD backpack. As a temporary debugging workaround, the LCD's SDA and SCL lines were connected directly to the nRF52840's 3.3 V I²C bus while the LCD remained powered at 5 V.

**This is not a recommended or electrically safe configuration**, as the backpack's pull-up resistors may expose the nRF52840 GPIO pins to 5 V.

A suitable I²C level shifter will be used for the final hardware configuration. Until then, the prototype should only be operated with safe voltage levels.

## Progress

Development milestones and implementation status are tracked in [PROGRESS.md](./PROGRESS.md).

### Commands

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
