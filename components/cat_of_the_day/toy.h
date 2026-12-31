// The toy itself: the box, one antic (the cup) and petting. Knows nothing about Tessera or the screen.
#pragma once
#include <stdint.h>

namespace esphome::cat_of_the_day {

struct Coat { const char *n; uint32_t a, b, d, e; enum Pat : uint8_t { PLAIN, TABBY, TUX, PATCH, MASK } p; };
struct Cat { Coat coat; const char *title, *first, *say; char name[32]; };
Cat catFor(int32_t day);                                  // the date is the seed: the same cat as on the Cheap Yellow Display

struct Toy {
  int32_t today = 0;                                      // local days since 1970; 0 while the date is not known
  Cat cat = catFor(0);
  bool boxed = true;
  float clock = 1, t0 = 1, opened = 0, bite = -9;
  void setToday(int32_t date);                            // a new day is a new cat, in a closed box
  void closeBox();
  void tap(float x, float y);                             // in art units, 320 x 240
  void tick(float dt);
  void draw(const char *note = nullptr);                  // after beginFrame(); `note` goes small in the corner
};

}  // namespace esphome::cat_of_the_day
