// Range tester: carry it through the house and see where a sensor would be heard.
// For a Seeed XIAO nRF52840 with a Wio-SX1262 radio, a small screen and one button.
//
// Press the button to switch it on. It then asks the home receiver every three seconds how well it
// was heard. Press again at the next place, and hold the button to switch it off. The result of each
// place goes to the receiver, once.
#include "sensor_node.h"

#include "range_logic.h"
#include "screen.h"

constexpr uint8_t PIN_BUTTON = D0;  // to GND

Button button;
Results results;       // on their way to the receiver
Place here;
bool armed = false;    // the button was seen up since the last walk, so a stuck one does not count

bool buttonDown() { return digitalRead(PIN_BUTTON) == LOW; }
void onButton() { button.edge(buttonDown(), millis()); }

void prepareSensor() {
  pinMode(PIN_BUTTON, INPUT_PULLUP);
  startScreen();
}

// Puts the oldest result that nobody confirmed into a report. Place 0: nothing to tell.
void addResult(sensorlink::Report& report) {
  if (results.empty()) {
    report.values.add(sensorlink::kCount, 0);
    return;
  }
  const Result& r = results.oldest();
  if (r.heard) report.values.add(sensorlink::kSignalNoise, r.signalDb);
  report.values.add(sensorlink::kCount, r.place);
}

sensorlink::Report newReport(uint16_t batteryMv) {
  sensorlink::Report report;
  report.nodeId = settings.nodeId;
  report.sequence = nextSequence();
  report.product = PRODUCT;
  report.batteryMv = batteryMv;
  if (batteryMv < BATTERY_SAVE_MV) report.flags |= sensorlink::kBatteryLow;
  if (settings.hasAppKey) report.flags |= sensorlink::kLorawanReady;
  addResult(report);
  return report;
}

// The receiver answers a repeated report again but counts it once. So the tests at one place all send
// the same report, and neither the receiver's list nor Boodskap fills up with them.
sensorlink::Report carrier;
bool haveCarrier = false, carrierHeard = false, carrierHasResult = false;

Test testReceiver(uint16_t batteryMv) {
  if (!haveCarrier || (carrierHeard && !results.empty())) {
    carrierHasResult = !results.empty();
    carrier = newReport(batteryMv);
    haveCarrier = true;
    carrierHeard = false;
  }
  sensorlink::Answer answer;
  const int8_t usualPower = powerDbm;
  powerDbm = TEST_POWER_DBM;
  Test test = {};
  test.heard = sendAndWait(carrier, answer);
  powerDbm = usualPower;
  if (test.heard) {
    test.thereDb = answer.snrDb;
    test.backDb = static_cast<int8_t>(lroundf(radio.getSNR()));
    if (carrierHasResult && !carrierHeard) results.removeOldest();
    carrierHeard = true;
  }
  return test;
}

// Asks the network how far the test was above its limit.
Test testGateway(uint16_t batteryMv) {
  Test test = {};
  if (!joinLorawan()) {
    if (failuresInARow < UINT16_MAX) failuresInARow++;  // the next try reaches further
    return test;
  }
  lorawan.setADR(false);
  lorawan.setDatarate(LORAWAN_TEST_DATARATE);
  lorawan.setDutyCycle(false);  // runNode() puts it back; LORAWAN_TESTS keeps this within bounds
  const bool hasResult = !results.empty();
  const uint16_t silentBefore = silentUplinks;
  silentUplinks = LINK_CHECK_EVERY;  // makes reportToGateway() ask with this one
  if (reportToGateway(newReport(batteryMv))) {
    uint8_t margin = 0, gateways = 0;
    test.heard = silentUplinks == 1 && lorawan.getMacLinkCheckAns(&margin, &gateways) == RADIOLIB_ERR_NONE && gateways > 0;
    if (test.heard) {
      const float signal = margin + LORAWAN_LIMIT_DB;
      test.thereDb = test.backDb = static_cast<int8_t>(lroundf(signal < 60 ? signal : 60));
      if (hasResult) results.removeOldest();
      failuresInARow = 0;
    }
  }
  if (!test.heard) silentUplinks = silentBefore + 1;
  lorawan.setADR(true);
  return test;
}

void finishPlace(uint16_t place) {
  if (here.count() == 0) return;
  Result r = {place, here.heard() > 0, 0};
  if (r.heard) r.signalDb = static_cast<int8_t>(here.averageDb());
  results.add(r);
  here.clear();
}

// From the press that switches the tester on until it is switched off
void walk() {
  wakeScreen();
  if (readBatteryMv() < BATTERY_STOP_MV) {
    showMessage("Battery empty", "Snap the pack out", "and charge it.");
    delay(4000);
    return sleepScreen();
  }
  if (!radioReady) radioReady = startRadio();
  if (!radioReady) {
    showMessage("No radio", "Check the two boards", "and the antenna.");
    delay(4000);
    return sleepScreen();
  }
  const bool viaGateway = settings.link == kLorawan;
  showMessage("Range tester", viaGateway ? "Asking the gateway" : "Asking the receiver", "Hold the button to stop");
  for (int i = 0; i < 100 && (buttonDown() || i < 12); i++) delay(100);

  button.clear();
  attachInterrupt(digitalPinToInterrupt(PIN_BUTTON), onButton, CHANGE);
  here.clear();
  haveCarrier = false;
  failuresInARow = 0;
  View view;
  view.gateway = viaGateway;
  view.wanted = viaGateway ? LORAWAN_TESTS : Place::kWindow;
  const float limitDb = viaGateway ? LORAWAN_LIMIT_DB : RECEIVER_LIMIT_DB;
  const uint32_t every = viaGateway ? LORAWAN_TEST_EVERY_MS : TEST_EVERY_MS;
  uint32_t pressedAt = millis(), testedAt = millis() - every;
  view.batteryMv = readBatteryMv();
  show(view);

  while (!Serial && millis() - pressedAt < OFF_AFTER_MS && view.batteryMv >= BATTERY_STOP_MV) {
    stillRunning();
    const Button::Press press = button.take(millis());
    if (press == Button::Press::kLong) break;
    if (press == Button::Press::kShort) {
      pressedAt = millis();
      testedAt = millis() - every;  // test at once
      if (here.count() > 0) {
        finishPlace(view.place);
        view.place++;
        view.verdict = Verdict::kWaiting;
        view.heard = view.tests = 0;
        show(view);
      }
    }
    const bool enough = viaGateway && here.count() >= LORAWAN_TESTS;
    if (enough || millis() - testedAt < every) {
      delay(20);
      continue;
    }
    testedAt = millis();
    view.batteryMv = readBatteryMv();  // before the radio pulls it down
    view.sending = true;
    show(view);
    const Test test = viaGateway ? testGateway(view.batteryMv) : testReceiver(view.batteryMv);
    here.add(test);
    view.sending = false;
    view.tests = here.count();
    view.heard = here.heard();
    view.verdict = here.verdict(limitDb);
    if (view.heard) view.spareDb = here.spareDb(limitDb);
    if (test.heard) {
      view.thereDb = test.thereDb;
      view.backDb = test.backDb;
    }
    show(view);
  }

  detachInterrupt(digitalPinToInterrupt(PIN_BUTTON));
  finishPlace(view.place);
  failuresInARow = 0;  // the last result may go out at once
  showMessage("Switched off", "The last result", "is on its way.");
  delay(1200);
  sleepScreen();
  radio.sleep();
}

// sensor_node.h asks this ten times a second while the tester rests.
bool reportNow() {
  if (!buttonDown()) armed = true;
  else if (armed) {
    armed = false;
    walk();
  }
  // Out of reach, it tries ten times in about eight minutes. After that the results wait for the
  // next report.
  return !results.empty() && failuresInARow < 10 && readBatteryMv() >= BATTERY_STOP_MV;
}

void measure(sensorlink::Report& report, float) { addResult(report); }

void reported(bool delivered) {
  if (delivered) results.removeOldest();
}

void setup() { beginNode(); }
void loop() { runNode(); }
