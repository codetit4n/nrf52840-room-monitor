# Progress

## 1. Project Setup

- [x] Set up bare-metal project with existing UARTE logger and TIMER driver
- [x] Connect SHT31 sensor and I²C LCD

## 2. TIMER-based Delays

- [x] Implement TIMER initialization and start/stop functions
- [x] Implement delay functions using TIMER
- [x] Test TIMER-based blocking delays

## 3. I²C (TWIM) Driver

- [x] Implement TWIM initialization using registers and EasyDMA
- [x] Implement blocking read/write operations
- [x] Implement error handling, timeouts, and peripheral recovery
- [ ] Debug I²C communication (ANACK/DNACK errors)
- [ ] Verify successful read/write transactions

## 4. SHT31 Sensor

- [ ] Verify sensor communication using status register
- [ ] Implement measurement commands and data reading
- [ ] Validate CRC and convert raw temperature/humidity values
- [ ] Verify readings over UART

## 5. LCD Display

- [x] Identify I²C backpack controller and verify power/contrast
- [ ] Confirm LCD I²C address
- [ ] Implement LCD initialization and text output
- [ ] Display temperature and humidity

## 6. Integration

- [ ] Update measurements approximately every 10 seconds
- [ ] Handle sensor errors
- [ ] Test continuous operation
- [ ] Document wiring and add demo
