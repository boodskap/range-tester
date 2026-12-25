// Runs the sketch itself: a walk through pretend rooms, with a pretend receiver that counts as the
// real one does. Runs on a computer: tests/run.sh
#include <cstdio>
#include <cstdlib>
#include <vector>

#include "range_tester.ino"

uint32_t fakeMs = 0;
bool fakeButtonDown = false, Serial = false, radioReady = true;
FakeSettings settings;
FakeWire Wire;
FakeRadio radio;
FakeLorawan lorawan;
int8_t powerDbm = 5;
uint16_t failuresInARow = 0, silentUplinks = 0, fakeBatteryMv = 4000;

static int failures = 0;
#define CHECK(x) do { if (!(x)) { std::printf("FAILED line %d: %s\n", __LINE__, #x); failures++; } } while (0)

// ---------- The button, pressed at set times ----------
struct Edge { uint32_t at; bool down; };
static std::vector<Edge> edges;
static void (*onChange)() = nullptr;
void attachInterrupt(uint32_t, void (*callback)(), uint32_t) { onChange = callback; }
void detachInterrupt(uint32_t) { onChange = nullptr; }
void delay(uint32_t ms) {
  for (; ms > 0; ms--) {
    fakeMs++;
    while (!edges.empty() && edges.front().at <= fakeMs) {
      fakeButtonDown = edges.front().down;
      edges.erase(edges.begin());
      if (onChange) onChange();
    }
  }
}
static void press(uint32_t at, uint32_t length) {
  edges.push_back({at, true});
  edges.push_back({at + length, false});
}

// ---------- The receiver: where the tester is depends on the time ----------
struct Room { uint32_t until; bool reach; int there, back; };
static std::vector<Room> rooms;
static const Room& room() {
  for (const Room& r : rooms) if (fakeMs < r.until) return r;
  return rooms.back();
}
static std::vector<sensorlink::Report> counted;  // reports with a new number, as Boodskap gets them
static uint32_t lastSequence = 0, sequence = 0;
static int transmissions = 0;
static void receive(const sensorlink::Report& r) {
  CHECK(r.sequence >= lastSequence);
  if (r.sequence > lastSequence) counted.push_back(r);
  lastSequence = r.sequence;
}
uint32_t nextSequence() { return ++sequence; }
bool startRadio() { return radioReady; }
bool sendAndWait(sensorlink::Report& report, sensorlink::Answer& answer) {
  CHECK(powerDbm == TEST_POWER_DBM);
  transmissions++;
  delay(270);
  if (!room().reach) return delay(ANSWER_WAIT_MS), false;
  receive(report);
  delay(230);
  answer.snrDb = static_cast<int8_t>(room().there);
  radio.snr = room().back;
  return true;
}
static bool joined = true;
bool joinLorawan() { return joined; }
bool reportToGateway(const sensorlink::Report& report) {
  CHECK(!lorawan.adr && silentUplinks % LINK_CHECK_EVERY == 0);
  transmissions++;
  delay(2500);
  lorawan.answered = room().reach;
  if (!room().reach) return silentUplinks++, true;
  receive(report);
  silentUplinks = 1;
  lorawan.margin = static_cast<uint8_t>(room().there);
  lorawan.gateways = 1;
  return true;
}

// Rests as sensor_node.h does, until something is to be told or the time is over
static bool rest(uint32_t ms) {
  const uint32_t start = fakeMs;
  while (fakeMs - start < ms) {
    if (reportNow()) return true;
    delay(SLEEP_STEP_MS);
  }
  return false;
}
static void report(bool reach) {
  sensorlink::Report r;
  r.sequence = nextSequence();
  measure(r, 25);
  if (reach) receive(r);
  if (!reach) failuresInARow++;
  reported(reach);
}
static bool shows(const char* text) { return screen.shown.find(text) != std::string::npos; }
static void startAgain() {
  counted.clear();
  edges.clear();
  transmissions = 0;
}

int main() {
  setup();
  CHECK(!screen.on && !Wire.on);
  CHECK(!rest(5000) && transmissions == 0);

  // Three places: a good one, one without reach, and a weak one. Then a long press.
  uint32_t t = fakeMs;
  rooms = {{t + 20000, true, 8, 6}, {t + 40000, false, 0, 0}, {t + 99000, true, -10, -4}};
  press(t + 1000, 200);
  press(t + 20000, 150);
  press(t + 40000, 150);
  press(t + 60000, 1700);
  CHECK(rest(90000));  // comes back to tell the last result
  CHECK(fakeMs - t < 65000);
  CHECK(!screen.on && !Wire.on && radio.asleep);
  CHECK(powerDbm == 5);  // the power for its own reports is as before
  CHECK(transmissions > 12);
  report(true);
  CHECK(!rest(60000));
  // Each place was counted once, though each was tested many times
  CHECK(counted.size() == 4);
  CHECK(counted[0].values.get(sensorlink::kCount, -1) == 0);
  CHECK(counted[1].values.get(sensorlink::kCount, 0) == 1 && counted[1].values.get(sensorlink::kSignalNoise, 0) == 6);
  CHECK(counted[2].values.get(sensorlink::kCount, 0) == 2 && !counted[2].values.find(sensorlink::kSignalNoise));
  CHECK(counted[3].values.get(sensorlink::kCount, 0) == 3 && counted[3].values.get(sensorlink::kSignalNoise, 0) == -10);

  // What the screen says at each place
  const struct { Room room; const char* word; const char* detail; } looks[] = {
      {{0, true, 8, 6}, "GOOD", "18 dB to spare"},
      {{0, true, -5, 3}, "FAIR", "There -5 dB   Back 3 dB"},
      {{0, true, -11, -9}, "WEAK", "1 dB to spare"},
      {{0, false, 0, 0}, "NOTHING", "Is the receiver on?"}};
  for (const auto& look : looks) {
    startAgain();
    rooms = {look.room};
    walk();  // runs until it switches itself off
    results = Results();
    haveCarrier = false;
    CHECK(transmissions >= 95 && transmissions <= 101);  // five minutes, a test every three seconds
    View v;
    here.clear();
    for (int i = 0; i < 5; i++) here.add(testReceiver(4000));
    v.verdict = here.verdict(RECEIVER_LIMIT_DB);
    v.tests = here.count();
    v.heard = here.heard();
    if (v.heard) v.spareDb = here.spareDb(RECEIVER_LIMIT_DB);
    v.thereDb = here.last().thereDb;
    v.backDb = here.last().backDb;
    wakeScreen();
    show(v);
    CHECK(shows(look.word) && shows(look.detail));
    sleepScreen();
    here.clear();
  }

  // Out of reach at the end: the result is kept, and it stops trying after a while
  startAgain();
  results = Results();
  haveCarrier = false;
  rooms = {{fakeMs + 15000, true, 0, 0}, {UINT32_MAX, false, 0, 0}};
  press(fakeMs + 1000, 200);
  press(fakeMs + 12000, 100);
  press(fakeMs + 30000, 1600);
  CHECK(rest(60000));
  int tries = 0;
  while (rest(5000) && tries < 50) report(false), tries++;
  CHECK(tries == 10 && results.count() == 1 && results.oldest().place == 2);
  report(true);  // the usual report, much later, brings it
  CHECK(results.empty() && counted.back().values.get(sensorlink::kCount, 0) == 2);

  // A button that is stuck starts one walk, not one after the other
  startAgain();
  failuresInARow = 0;
  rooms = {{UINT32_MAX, true, 0, 0}};
  edges.push_back({fakeMs + 500, true});
  CHECK(rest(400000));
  report(true);
  const int sent = transmissions;
  CHECK(!rest(3600000) && transmissions == sent);
  fakeButtonDown = false;

  // LoRaWAN: three tests a place, and the network's margin
  startAgain();
  settings.link = kLorawan;
  rooms = {{UINT32_MAX, true, 15, 0}};
  press(fakeMs + 500, 200);
  press(fakeMs + 60000, 200);
  press(fakeMs + 120000, 1600);
  CHECK(rest(200000));
  CHECK(transmissions == 2 * LORAWAN_TESTS && lorawan.adr);
  report(true);
  CHECK(counted.back().values.get(sensorlink::kCount, 0) == 2);
  CHECK(counted.back().values.get(sensorlink::kSignalNoise, 0) == 3);  // 15 dB above a limit of -12.5
  // The network does not let it in
  joined = false;
  startAgain();
  press(fakeMs + 500, 200);
  press(fakeMs + 60000, 1600);
  CHECK(rest(100000));
  CHECK(transmissions == 0 && !results.oldest().heard);
  results = Results();

  // An empty battery: no test
  startAgain();
  settings.link = kHomeReceiver;
  fakeBatteryMv = 3200;
  press(fakeMs + 500, 200);
  CHECK(!rest(20000) && transmissions == 0 && !screen.on);

  std::printf(failures ? "%d checks failed\n" : "Sketch: all checks passed\n", failures);
  return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
