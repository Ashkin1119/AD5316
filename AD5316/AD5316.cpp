#include "AD5316.h"
#include <Wire.h>

AD5316::AD5316(uint8_t address) {
  _address = address;
}

void AD5316::begin() {
  Wire.begin();
}

bool AD5316::writeDAC(uint8_t channel, uint16_t value) {
  if (channel > 3) return false;
  if (value > 0x03FF) value = 0x03FF; // clamp to 10-bit

  uint8_t pointer = (1 << channel); // channel select bits

  // Control bits: GAIN=0, BUF=0, CLR=1, PD=1 (0b0011)
  uint16_t control = 0b0011;
  uint16_t word = (control << 12) | ((value & 0x03FF) << 2);

  uint8_t hi = (word >> 8) & 0xFF;
  uint8_t lo = word & 0xFF;

  Wire.beginTransmission(_address);
  Wire.write(pointer);
  Wire.write(hi);
  Wire.write(lo);
  uint8_t err = Wire.endTransmission();

  return (err == 0);
}

bool AD5316::readDAC(uint8_t channel, uint16_t &outValue) {
  if (channel > 3) return false;
  uint8_t pointer = (1 << channel);

  // Write pointer (no stop)
  Wire.beginTransmission(_address);
  Wire.write(pointer);
  uint8_t err = Wire.endTransmission(false);
  if (err != 0) {
    Wire.endTransmission(true);
    return false;
  }

  // Read two bytes back
  uint8_t n = Wire.requestFrom(_address, (uint8_t)2);
  if (n < 2) return false;

  uint8_t hi = Wire.read();
  uint8_t lo = Wire.read();
  uint16_t word = ((uint16_t)hi << 8) | lo;

  outValue = (word >> 2) & 0x03FF;
  return true;
}
