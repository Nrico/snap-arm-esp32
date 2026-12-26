// Sends pulses to the four servos, through a PCA9685 servo board or straight from the ESP32's pins.
#pragma once
#include <Arduino.h>
#include "arm_motion.h"

#ifdef SERVO_BOARD
#include <Wire.h>
#include "pca9685.h"

static const int CHANNEL[JOINTS] = {0, 1, 2, 3};   // where turn, lift, elbow and jaw plug in
static int sent[JOINTS] = {-1, -1, -1, -1};

inline bool pcaWrite(uint8_t reg, const uint8_t *b, int n) {
  Wire.beginTransmission(PCA_ADDR);
  Wire.write(reg);
  Wire.write(b, n);
  return Wire.endTransmission() == 0;
}
inline bool pcaWrite(uint8_t reg, uint8_t v) { return pcaWrite(reg, &v, 1); }

// Call this after the screen has started: the two share the same pair of wires.
inline bool servosBegin() {
  bool ok = pcaWrite(PCA_ALL_OFF_H, PCA_FULL_OFF) && pcaWrite(PCA_MODE1, PCA_SLEEP) &&
            pcaWrite(PCA_PRESCALE, pcaPrescale()) && pcaWrite(PCA_MODE1, PCA_AUTO);
  delay(1);                                        // its clock needs half a millisecond to start
  for (int j = 0; j < JOINTS; j++) sent[j] = -1;
  return ok;
}

// us is the pulse length. 0 lets the servo go limp.
inline void servoPulse(int j, int us) {
  if (us == sent[j]) return;                       // nothing new, so leave the wires free for the screen
  uint8_t b[4];
  pcaBytes(CHANNEL[j], us, b);
  if (pcaWrite(PCA_LED0 + 4 * CHANNEL[j], b, 4)) sent[j] = us;
}

#else
static const int PIN[JOINTS] = {3, 4, 1, 10};      // turn, lift, elbow, jaw. 5 and 6 are the screen; 2, 8 and 9 set the boot mode

inline bool servosBegin() {
  bool ok = true;
  for (int j = 0; j < JOINTS; j++) { ok &= ledcAttach(PIN[j], 50, 14); ledcWrite(PIN[j], 0); }
  return ok;
}
inline void servoPulse(int j, int us) { ledcWrite(PIN[j], (uint32_t)us * 16384 / 20000); }
#endif
