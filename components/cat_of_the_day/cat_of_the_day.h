#pragma once
#include "esphome/components/smart_display/plugin_api.h"
#include "esphome/core/component.h"
#include "toy.h"

namespace esphome::cat_of_the_day {

class CatTile;

// One toy for the whole screen; a tile is a window on it.
class CatOfTheDay : public Component, public tessera::Plugin {
 public:
  void setup() override;
  float get_setup_priority() const override { return setup_priority::DATA; }
  void on_interval(uint32_t now) override;                // every 250 ms: the toy's only clock
  void on_standby(bool dark) override { dark_ = dark; }
  void before_update() override;

  Toy &toy() { return toy_; }
  void enter(CatTile *tile);
  void leave(CatTile *tile);

 private:
  Toy toy_;
  tessera::List<CatTile *> tiles_;
  uint32_t last_ = 0;
  bool dark_ = false;
};

}  // namespace esphome::cat_of_the_day
