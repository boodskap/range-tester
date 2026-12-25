// What the tester makes of its tests. No Arduino code, so it is tested on a computer: tests/run.sh
#pragma once
#include <math.h>
#include <stddef.h>
#include <stdint.h>

enum class Verdict : uint8_t { kWaiting, kGood, kFair, kWeak, kNone };

// A radio signal can be lost by a door that closes or a person who walks past: that takes about
// 5 to 10 dB. So a good place has 10 dB to spare, on its worst test.
constexpr int GOOD_SPARE_DB = 10;
constexpr int FAIR_SPARE_DB = 4;

struct Test {
  bool heard;       // sent, and the answer came back
  int8_t thereDb;   // signal above noise at the receiver or the gateway
  int8_t backDb;    // signal above noise of its answer, here
  int8_t weaker() const { return thereDb < backDb ? thereDb : backDb; }
};

// The last few tests at one place
class Place {
 public:
  static constexpr uint8_t kWindow = 5;

  void clear() { count_ = next_ = 0; }
  void add(const Test& test) {
    tests_[next_] = test;
    next_ = (next_ + 1) % kWindow;
    if (count_ < kWindow) count_++;
  }
  uint8_t count() const { return count_; }
  uint8_t heard() const {
    uint8_t n = 0;
    for (uint8_t i = 0; i < count_; i++) n += tests_[i].heard;
    return n;
  }
  const Test& last() const { return tests_[(next_ + kWindow - 1) % kWindow]; }

  // The lowest and the average signal above noise, in the weaker direction. Only if heard() > 0.
  int lowestDb() const {
    int lowest = INT8_MAX;
    for (uint8_t i = 0; i < count_; i++) {
      if (tests_[i].heard && tests_[i].weaker() < lowest) lowest = tests_[i].weaker();
    }
    return lowest;
  }
  int averageDb() const {
    int sum = 0;
    for (uint8_t i = 0; i < count_; i++) if (tests_[i].heard) sum += tests_[i].weaker();
    return static_cast<int>(lroundf(static_cast<float>(sum) / heard()));
  }
  // How far the weakest test was above the limit where nothing can be read any more
  int spareDb(float limitDb) const {
    const int spare = static_cast<int>(floorf(lowestDb() - limitDb));
    return spare > 0 ? spare : 0;
  }

  Verdict verdict(float limitDb) const {
    if (count_ == 0) return Verdict::kWaiting;
    if (heard() == 0) return Verdict::kNone;
    const uint8_t missed = count_ - heard();
    const int spare = spareDb(limitDb);
    if (missed == 0 && spare >= GOOD_SPARE_DB) return Verdict::kGood;
    if (missed <= 1 && heard() >= 2 && spare >= FAIR_SPARE_DB) return Verdict::kFair;
    if (missed == 0 && spare >= FAIR_SPARE_DB) return Verdict::kFair;
    return Verdict::kWeak;
  }

 private:
  Test tests_[kWindow] = {};
  uint8_t count_ = 0, next_ = 0;
};

// Results of finished places that the receiver has not confirmed yet, the oldest first.
struct Result {
  uint16_t place;
  bool heard;
  int8_t signalDb;
};
class Results {
 public:
  static constexpr uint8_t kRoom = 16;
  bool empty() const { return count_ == 0; }
  uint8_t count() const { return count_; }
  const Result& oldest() const { return list_[0]; }
  void add(const Result& result) {
    if (count_ == kRoom) removeOldest();
    list_[count_++] = result;
  }
  void removeOldest() {
    if (count_ == 0) return;
    count_--;
    for (uint8_t i = 0; i < count_; i++) list_[i] = list_[i + 1];
  }

 private:
  Result list_[kRoom] = {};
  uint8_t count_ = 0;
};

// Tells a short press from a long one. The pin's interrupt calls edge(), so no press is missed
// while the radio is busy.
class Button {
 public:
  enum class Press : uint8_t { kNothing, kShort, kLong };
  static constexpr uint32_t kBounceMs = 30, kLongMs = 1500;

  void clear() { down_ = false; pending_ = false; }
  void edge(bool down, uint32_t now) {
    if (down == down_) return;
    down_ = down;
    if (down) downAt_ = now;
    else if (now - downAt_ >= kBounceMs) {
      pending_ = true;
      long_ = now - downAt_ >= kLongMs;
    }
  }
  Press take(uint32_t now) {
    if (pending_) {
      pending_ = false;
      return long_ ? Press::kLong : Press::kShort;
    }
    if (down_ && now - downAt_ >= kLongMs) {
      down_ = false;
      return Press::kLong;
    }
    return Press::kNothing;
  }

 private:
  volatile bool down_ = false, pending_ = false, long_ = false;
  volatile uint32_t downAt_ = 0;
};
