// The toy itself: cats, antics, box, petting and Cat-alog. Knows nothing about Tessera or the screen.
#pragma once
#include <stdint.h>

namespace esphome::cat_of_the_day {

struct Coat { const char *n; uint32_t a, b, d, e; enum Pat : uint8_t { PLAIN, TABBY, TUX, PATCH, MASK } p; };
struct Cat { Coat coat; const char *title, *first, *say; int antic; int32_t day; char name[32]; };
Cat catFor(int32_t day, int force = -1);                  // the date is the seed: the same cat as on the Cheap Yellow Display
extern const int ANTIC_COUNT;
const char *anticName(int i);

enum Mode : uint8_t { M_BOX, M_CAT, M_LOG };
struct Toy {
  int32_t today = 0, day = 0;                             // local days since 1970; 0 while the date is not known
  Cat cat = catFor(0);
  Mode mode = M_BOX;
  float clock = 1, t0 = 1, opened = 0, bite = -9;
  int page = 0;                                           // of the Cat-alog
  uint8_t found[64] = {};                                 // the last 512 days, one bit each: the boxes that were opened
  bool changed = false;                                   // found[] needs saving
  bool has(int32_t d) const;
  void start(int32_t date);                               // after found[] was read back
  void setToday(int32_t date);                            // a new day is a new cat, in a closed box
  void tap(float x, float y);                             // in art units, 320 x 240
  void tick(float dt);
  void draw(const char *note = nullptr);                  // after beginFrame(); `note` goes small in the corner
};

}  // namespace esphome::cat_of_the_day
