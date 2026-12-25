// Stands in for the shared sensor_node.h, with a pretend receiver, gateway and battery.
#pragma once
#include "Arduino.h"
#include "config.h"
#include "sensor_link.h"

void prepareSensor();
void measure(sensorlink::Report& report, float chipC);
bool reportNow();
void reported(bool delivered);

enum Link : uint8_t { kHomeReceiver = 0, kLorawan = 1 };
struct FakeSettings { uint8_t link = kHomeReceiver; bool hasAppKey = false; uint16_t nodeId = 7; };
extern FakeSettings settings;
extern bool radioReady;
extern int8_t powerDbm;
extern uint16_t failuresInARow, silentUplinks, fakeBatteryMv;
constexpr uint16_t LINK_CHECK_EVERY = 24;
constexpr int RADIOLIB_ERR_NONE = 0;

struct FakeRadio {
  float snr = 0;
  bool asleep = false;
  float getSNR() const { return snr; }
  void sleep() { asleep = true; }
};
extern FakeRadio radio;
struct FakeLorawan {
  bool adr = true;
  uint8_t margin = 0, gateways = 0;
  bool answered = false;
  void setADR(bool on = true) { adr = on; }
  int setDatarate(uint8_t) { return 0; }
  void setDutyCycle(bool) {}
  int getMacLinkCheckAns(uint8_t* m, uint8_t* g) {
    if (!answered) return -1;
    *m = margin;
    *g = gateways;
    return RADIOLIB_ERR_NONE;
  }
};
extern FakeLorawan lorawan;

uint32_t nextSequence();
bool startRadio();
bool joinLorawan();
bool sendAndWait(sensorlink::Report& report, sensorlink::Answer& answer);
bool reportToGateway(const sensorlink::Report& report);
inline uint16_t readBatteryMv() { return fakeBatteryMv; }
inline void stillRunning() {}
inline void beginNode() { prepareSensor(); }
inline void runNode() {}
