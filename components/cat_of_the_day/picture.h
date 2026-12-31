// The picture on the glass and the one being drawn. Only what moved since the last picture is drawn again, strip by strip.
// No LVGL and no Tessera in here, so it is tested on a computer.
#pragma once
#include <algorithm>
#include <cstring>
#include "draw.h"

namespace esphome::cat_of_the_day {

constexpr int STRIP_ROWS = 8, MAX_STRIPS = int(ART_H * MAX_SCALE) / STRIP_ROWS;
constexpr size_t STRIP_BYTES = size_t(ART_W * MAX_SCALE) * STRIP_ROWS * 2;   // 10 KB

class Picture {
 public:
  uint16_t *front{}, *back{};                             // on the glass, and being drawn; back may be missing
  int width = 0, height = 0;

  void fresh() { whole_ = 2; }                            // neither holds a picture that draw.cpp remembers
  // After the toy recorded itself.
  void begin() {
    changes(now_, STRIP_ROWS);
    if (whole_) for (Span &s : now_) s = {0, int16_t(width - 1)};
    for (int i = 0; i < MAX_STRIPS; i++) {                // back is a picture behind: what moved last time is missing there
      todo_[i] = now_[i];
      if (back) todo_[i].add(last_[i].x0, last_[i].x1);
      last_[i] = now_[i];
    }
    if (whole_) whole_--;
    at_ = 0;
  }
  // The next strip that has something to draw; false when there is none left, and the new picture is `front`.
  bool strip(uint16_t *fast) {
    while (at_ < strips() && todo_[at_].empty()) at_++;
    if (at_ >= strips()) { if (back) std::swap(front, back); return false; }
    const Span s = todo_[at_]; const int y = at_++ * STRIP_ROWS, rows = std::min(STRIP_ROWS, height - y);
    paintRows(y, rows, s.x0, s.x1, fast);
    uint16_t *to = (back ? back : front) + size_t(y) * width;
    for (int r = 0; r < rows; r++) memcpy(to + r * width + s.x0, fast + r * width + s.x0, size_t(s.x1 - s.x0 + 1) * 2);
    return true;
  }
  // The boxes in which this picture differs from the one before: f(x0, y0, x1, y1), inclusive.
  template <class F> void changed(F f) const {
    for (int i = 0; i < strips();) {
      if (now_[i].empty()) { i++; continue; }
      Span s = now_[i]; const int from = i;
      while (++i < strips() && !now_[i].empty()) s.add(now_[i].x0, now_[i].x1);
      f(s.x0, from * STRIP_ROWS, s.x1, std::min(i * STRIP_ROWS, height) - 1);
    }
  }

 private:
  int strips() const { return (height + STRIP_ROWS - 1) / STRIP_ROWS; }
  Span now_[MAX_STRIPS], last_[MAX_STRIPS], todo_[MAX_STRIPS];
  int at_ = 0, whole_ = 2;
};

}  // namespace esphome::cat_of_the_day
