/*
 * Minimal host stand-in for the Arduino core, just enough to run the
 * LocalNetwork sketches on a computer. Time does not pass in delay().
 * SPDX-License-Identifier: MIT
 */
#ifndef LORALOCAL_HOST_ARDUINO_H
#define LORALOCAL_HOST_ARDUINO_H

#include <cstdint>
#include <cstdio>
#include <cstdlib>

#define F(text) (text)

static inline void delay(unsigned long) {}

/* Small fixed-seed generator, so every run prints the same values. */
static inline long random(long low, long high) {
  static uint32_t state = 1;
  state = state * 1103515245u + 12345u;
  return low + (long)((state >> 16) % (uint32_t)(high - low));
}

struct HostSerial {
  void begin(unsigned long) {}
  void print(const char* text) { std::fputs(text, stdout); }
  void println(const char* text) { std::puts(text); }
};
static HostSerial Serial;

void setup();
void loop();

#endif
