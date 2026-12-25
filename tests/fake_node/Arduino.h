// Just enough of Arduino to run the sketch on a computer. Time passes only in delay().
#pragma once
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

enum { LOW, HIGH, INPUT, OUTPUT, INPUT_PULLUP, CHANGE, D0 = 0, D6 = 6, D7 = 7 };
extern uint32_t fakeMs;
extern bool fakeButtonDown;
extern bool Serial;  // whether somebody has the USB serial port open
void delay(uint32_t ms);
void attachInterrupt(uint32_t pin, void (*callback)(), uint32_t mode);
void detachInterrupt(uint32_t pin);
inline uint32_t digitalPinToInterrupt(uint32_t pin) { return pin; }
inline uint32_t millis() { return fakeMs; }
inline void pinMode(uint8_t, uint8_t) {}
inline int digitalRead(uint8_t) { return fakeButtonDown ? LOW : HIGH; }
