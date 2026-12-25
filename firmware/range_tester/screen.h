// What the small screen shows: 128 x 64 dots, SSD1306, on D6 (SDA) and D7 (SCL).
#pragma once
#include <U8g2lib.h>
#include <Wire.h>
#include <stdio.h>

#include "range_logic.h"

constexpr uint8_t PIN_SDA = D6, PIN_SCL = D7;

// A 1.3 inch module usually has an SH1106 in place of the SSD1306: change that word here.
// Is the picture upside down in your case? Change U8G2_R0 to U8G2_R2.
U8G2_SSD1306_128X64_NONAME_F_HW_I2C screen(U8G2_R0, U8X8_PIN_NONE);

struct View {
  Verdict verdict = Verdict::kWaiting;
  uint16_t place = 1;
  int spareDb = 0, thereDb = 0, backDb = 0;
  uint8_t heard = 0, tests = 0, wanted = 0;  // wanted: tests for a full answer
  bool gateway = false;                      // LoRaWAN: only one direction is known
  bool sending = false;
  uint16_t batteryMv = 0;
};

inline const char* wordFor(Verdict v) {
  switch (v) {
    case Verdict::kGood: return "GOOD";
    case Verdict::kFair: return "FAIR";
    case Verdict::kWeak: return "WEAK";
    case Verdict::kNone: return "NOTHING";
    default: return "WAIT";
  }
}

inline void startScreen() {
  Wire.setPins(PIN_SDA, PIN_SCL);
  screen.begin();
  screen.setPowerSave(1);
  Wire.end();
}
inline void wakeScreen() {
  Wire.begin();
  screen.setPowerSave(0);
}
inline void sleepScreen() {
  screen.clearBuffer();
  screen.sendBuffer();
  screen.setPowerSave(1);
  Wire.end();
}

inline void drawCentred(int y, const char* text) { screen.drawStr((128 - screen.getStrWidth(text)) / 2, y, text); }

inline void showMessage(const char* title, const char* line1, const char* line2 = "") {
  screen.clearBuffer();
  screen.setFont(u8g2_font_helvB12_tr);
  drawCentred(14, title);
  screen.setFont(u8g2_font_helvR08_tr);
  drawCentred(36, line1);
  drawCentred(52, line2);
  screen.sendBuffer();
}

inline void drawBattery(int x, int y, uint16_t mv) {
  // Four steps are as much as the voltage of a lithium cell can tell
  const int full = mv >= 3950 ? 4 : mv >= 3800 ? 3 : mv >= 3700 ? 2 : mv >= 3550 ? 1 : 0;
  screen.drawFrame(x, y, 19, 10);
  screen.drawBox(x + 19, y + 3, 2, 4);
  for (int i = 0; i < full; i++) screen.drawBox(x + 2 + i * 4, y + 2, 3, 6);
}

// The top 16 rows are the yellow part of a two-colour screen, so the heading stays inside them.
inline void show(const View& v) {
  char text[32];
  screen.clearBuffer();
  screen.setFont(u8g2_font_helvB10_tr);
  snprintf(text, sizeof(text), "Place %u", v.place);
  screen.drawStr(0, 12, text);
  if (v.sending) screen.drawDisc(98, 6, 3);
  drawBattery(107, 1, v.batteryMv);

  screen.setFont(u8g2_font_helvB18_tr);
  screen.drawStr(0, 38, wordFor(v.verdict));
  // One square for each test: filled when it was answered
  for (uint8_t i = 0; i < v.wanted; i++) {
    const int y = 38 - 4 - i * 4;
    if (i < v.heard) screen.drawBox(118, y, 10, 3);
    else if (i < v.tests) screen.drawFrame(118, y, 10, 3);
    else screen.drawHLine(121, y + 1, 4);
  }

  screen.setFont(u8g2_font_helvR08_tr);
  if (v.verdict == Verdict::kWaiting) {
    screen.drawStr(0, 50, "Testing. Stand still.");
  } else if (v.verdict == Verdict::kNone) {
    screen.drawStr(0, 50, "No answer here.");
    screen.drawStr(0, 62, v.gateway ? "Is a gateway in range?" : "Is the receiver on?");
  } else {
    snprintf(text, sizeof(text), "%d dB to spare", v.spareDb);
    screen.drawStr(0, 50, text);
    snprintf(text, sizeof(text), "%u of %u", v.heard, v.tests);
    screen.drawStr(128 - screen.getStrWidth(text), 50, text);
    if (v.gateway) snprintf(text, sizeof(text), "Signal %d dB", v.thereDb);
    else snprintf(text, sizeof(text), "There %d dB   Back %d dB", v.thereDb, v.backDb);
    screen.drawStr(0, 62, text);
  }
  screen.sendBuffer();
}
