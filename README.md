# nrf52840-room-monitor

> [!NOTE]
> **Status: Functionally complete — final hardware verification pending.**
>
> The bare-metal nRF52840 DK prototype is operational. Final I²C level shifting, stability testing, and wiring documentation remain before release.

A bare-metal room temperature and humidity monitor built with the nRF52840, SHT31 sensor, and an I²C LCD display. Features handwritten peripheral drivers without relying on an SDK or HAL.

## Current Demo

**Room Monitor Prototype**

<table>
  <tr>
    <td width="50%">
      <img src="docs/physical-setup.jpeg" alt="Room monitor physical setup" width="100%">
    </td>
    <td width="50%">
      <img src="docs/lcd-demo.jpeg" alt="LCD showing temperature and humidity" width="100%">
    </td>
  </tr>
</table>

**UARTE Output**

<img src="docs/uarte-demo.gif" alt="Temperature and humidity readings over UARTE" width="400">

## Hardware

- [nRF52840 Development Kit](https://www.nordicsemi.com/Products/Development-hardware/nRF52840-DK)
- GY-SHT31-D temperature and humidity sensor
- 1602A LCD with PCF8574 I²C backpack
- Bidirectional I²C level shifter (final integration pending)

## Software

Bare-metal C, register-level TWIM (I²C) with EasyDMA, UARTE logging, TIMER-based delays, SHT31 driver with CRC-8 validation, and HD44780 LCD driver in 4-bit mode.

## Implementation

The nRF52840 communicates with the SHT31 sensor and PCF8574 LCD backpack over I²C. Temperature and relative humidity are measured every 5 seconds, validated using CRC-8, and displayed on the LCD and over UARTE.

The LCD driver implements 4-bit initialization and character output through the PCF8574 I²C expander.

The project focuses on learning I²C communication and implementing peripheral drivers directly using hardware registers.

### Hardware Note

The initially tested TXS0108E level shifter did not reliably communicate with the LCD backpack. During debugging, the LCD's SDA and SCL lines were temporarily connected directly to the nRF52840's I²C bus while the LCD remained powered at 5 V.

**This configuration is not electrically safe or recommended**, as the backpack's pull-up resistors may expose the nRF52840 GPIO pins to 5 V.

A dedicated I²C level shifter has been ordered. Final wiring and reliability testing are pending, and the hardware documentation will be updated after verification.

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

## Future Work

A compact, battery-powered version using a smaller nRF52840 board may be explored independently. It is outside the scope of this prototype.
