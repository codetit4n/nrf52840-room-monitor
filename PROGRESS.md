# Progress

> [!NOTE]
> **Status: Functionally complete — pending final hardware verification.**
>
> The nRF52840 DK prototype successfully measures temperature and humidity, validates readings using CRC-8, and displays them on the LCD and over UARTE. Final I²C level shifting, wiring documentation, and reliability testing remain.

## 1. Project Setup

- [x] Set up bare-metal project with existing UARTE logger and TIMER driver
- [x] Connect and test SHT31 sensor and I²C LCD
- [ ] Finalize wiring with the new I²C level shifter

## 2. TIMER-based Delays

- [x] Implement TIMER initialization and start/stop functions
- [x] Implement delay functions using TIMER
- [x] Test TIMER-based blocking delays

## 3. I²C (TWIM) Driver

- [x] Implement TWIM initialization using registers and EasyDMA
- [x] Implement blocking read/write operations
- [x] Implement error handling, timeouts, and peripheral recovery
- [x] Debug I²C communication (ANACK/DNACK errors)
- [x] Verify successful read/write transactions using logic analyzer

## 4. SHT31 Sensor

- [x] Verify sensor communication over I²C
- [x] Implement measurement commands and data reading
- [x] Implement CRC-8 validation
- [x] Convert raw data to temperature (°C) and relative humidity (%RH)
- [x] Verify continuous readings over UARTE

## 5. LCD Display

- [x] Identify PCF8574 I²C backpack controller and verify power/contrast
- [x] Confirm LCD I²C address (`0x27`)
- [x] Implement LCD initialization in 4-bit mode
- [x] Implement character and text output
- [x] Display temperature and humidity

## 6. Integration

- [x] Display updated measurements every 5 seconds
- [x] Log temperature and humidity over UARTE
- [x] Handle SHT31 communication and CRC errors
- [x] Handle LCD communication errors
- [ ] Verify reliable continuous operation with final wiring

## 7. Final Documentation

- [x] Document implementation and development progress
- [x] Add UARTE and LCD demos
- [ ] Update physical setup photograph with final wiring
- [ ] Add circuit/wiring diagram
- [ ] Finalize and create v1.0 release
