// The numbers a PCA9685 servo board needs. No Arduino code, so test_host can run it.
#pragma once
#include <stdint.h>

static const uint8_t PCA_ADDR = 0x40;               // no address pads soldered
static const uint8_t PCA_MODE1 = 0x00, PCA_LED0 = 0x06, PCA_ALL_OFF_H = 0xFD, PCA_PRESCALE = 0xFE;
static const uint8_t PCA_SLEEP = 0x10, PCA_AUTO = 0x20, PCA_FULL_OFF = 0x10;
static const uint32_t PCA_CLOCK = 25000000;         // the chip's own clock, only roughly this on a real board

// The setting for 50 pulses a second.
inline uint8_t pcaPrescale() { return (uint8_t)((PCA_CLOCK + 4096 * 50 / 2) / (4096 * 50) - 1); }

// How many of the 4096 steps in each cycle the pulse lasts. 0 us means no pulse.
inline uint16_t pcaSteps(int us) {
  uint32_t perStep = pcaPrescale() + 1;
  return (uint16_t)(((uint64_t)us * PCA_CLOCK / perStep + 500000) / 1000000);
}

// The four bytes for one servo. Pulses start at different times, so the servos don't all pull at once.
inline void pcaBytes(int channel, int us, uint8_t out[4]) {
  uint16_t n = pcaSteps(us), on = n ? channel * 1000 : 0, off = on + n;
  out[0] = on & 255; out[1] = on >> 8; out[2] = off & 255; out[3] = n ? off >> 8 : PCA_FULL_OFF;
}
