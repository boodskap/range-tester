// Checks the verdicts, the list of results and the button. Runs on a computer: tests/run.sh
#include <cstdio>
#include <cstdlib>

#include "../firmware/range_tester/range_logic.h"

static int failures = 0;
#define CHECK(x) do { if (!(x)) { std::printf("FAILED line %d: %s\n", __LINE__, #x); failures++; } } while (0)

constexpr float LIMIT = -12.5f;
static Test heard(int there, int back) { return {true, static_cast<int8_t>(there), static_cast<int8_t>(back)}; }
static const Test lost = {false, 0, 0};

static Place placeWith(int answered, int missed, int db) {
  Place p;
  for (int i = 0; i < answered; i++) p.add(heard(db, db + 3));
  for (int i = 0; i < missed; i++) p.add(lost);
  return p;
}

int main() {
  Place p;
  CHECK(p.verdict(LIMIT) == Verdict::kWaiting);
  p.add(heard(8, 9));
  CHECK(p.verdict(LIMIT) == Verdict::kGood && p.spareDb(LIMIT) == 20);
  p.add(heard(9, -3));  // the weaker direction counts, and the worst test
  CHECK(p.lowestDb() == -3 && p.spareDb(LIMIT) == 9 && p.verdict(LIMIT) == Verdict::kFair);
  CHECK(p.averageDb() == 3);  // of 8 and -3

  CHECK(placeWith(5, 0, -2).verdict(LIMIT) == Verdict::kGood);
  CHECK(placeWith(5, 0, -3).verdict(LIMIT) == Verdict::kFair);
  CHECK(placeWith(5, 0, -8).verdict(LIMIT) == Verdict::kFair);
  CHECK(placeWith(5, 0, -9).verdict(LIMIT) == Verdict::kWeak);
  CHECK(placeWith(4, 1, 5).verdict(LIMIT) == Verdict::kFair);
  CHECK(placeWith(3, 2, 5).verdict(LIMIT) == Verdict::kWeak);
  CHECK(placeWith(1, 1, 5).verdict(LIMIT) == Verdict::kWeak);
  CHECK(placeWith(0, 1, 0).verdict(LIMIT) == Verdict::kNone);
  CHECK(placeWith(1, 0, -14).spareDb(LIMIT) == 0);

  // Only the last five tests count
  p.clear();
  for (int i = 0; i < 5; i++) p.add(lost);
  for (int i = 0; i < 4; i++) p.add(heard(6, 6));
  CHECK(p.count() == 5 && p.heard() == 4 && p.verdict(LIMIT) == Verdict::kFair);
  p.add(heard(6, 6));
  CHECK(p.verdict(LIMIT) == Verdict::kGood && p.last().thereDb == 6);

  // The list keeps the newest results when it is full
  Results r;
  r.removeOldest();
  CHECK(r.empty());
  for (uint16_t i = 1; i <= Results::kRoom + 2; i++) r.add({i, true, 0});
  CHECK(r.count() == Results::kRoom && r.oldest().place == 3);
  r.removeOldest();
  CHECK(r.oldest().place == 4);

  // The button: bounces, a short press, a long one that acts before it is let go
  Button b;
  using Press = Button::Press;
  b.edge(true, 100); b.edge(false, 101); b.edge(true, 102);
  CHECK(b.take(110) == Press::kNothing);
  b.edge(false, 300); b.edge(true, 301); b.edge(false, 303);
  CHECK(b.take(310) == Press::kShort && b.take(311) == Press::kNothing);
  b.edge(true, 1000);
  CHECK(b.take(2400) == Press::kNothing && b.take(2500) == Press::kLong);
  b.edge(false, 2700);
  CHECK(b.take(2800) == Press::kNothing);
  // Held and let go while the radio was busy
  b.edge(true, 5000); b.edge(false, 6600);
  CHECK(b.take(6700) == Press::kLong);

  std::printf(failures ? "%d checks failed\n" : "Logic: all checks passed\n", failures);
  return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
