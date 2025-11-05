#pragma once

#include <Wire.h>

class AD5316 {
public:
  // Constructor: pass I2C address (default 0x0C)
  explicit AD5316(uint8_t address = 0x0C);

  // Must be called once in setup()
  void begin();

  // Write a 10-bit value (0–1023) to a DAC channel (0–3)
  bool writeDAC(uint8_t channel, uint16_t value);

  // Read back the current value from a DAC channel
  bool readDAC(uint8_t channel, uint16_t &outValue);

private:
  uint8_t _address;  // I2C address of the DAC
};
