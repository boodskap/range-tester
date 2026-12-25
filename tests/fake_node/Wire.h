#pragma once
#include "Arduino.h"
struct FakeWire {
  bool on = false;
  void setPins(uint8_t, uint8_t) {}
  void begin() { on = true; }
  void end() { on = false; }
};
extern FakeWire Wire;
