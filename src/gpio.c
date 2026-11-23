#include "gpio.h"

inline void set_pin_output(uint8_t pin) { GPIO_P0_DIR |= (1u << pin); }
inline void set_pin_input(uint8_t pin) { GPIO_P0_DIR &= ~(1u << pin); }
inline void set_pin_high(uint8_t pin) { GPIO_P0_OUT |= (1u << pin); }
inline void set_pin_low(uint8_t pin) { GPIO_P0_OUT &= ~(1u << pin); }

inline void set_pin_i2c(uint8_t pin) {
  // DIR=input, INPUT=connected, PULL=disabled, DRIVE=S0D1
  P0_CNF(pin) = (6u << 8);
}
