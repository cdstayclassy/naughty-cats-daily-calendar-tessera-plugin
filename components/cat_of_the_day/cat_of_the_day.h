#pragma once
#include "esphome/components/smart_display/plugin_api.h"
#include "esphome/core/component.h"
#include "esphome/core/preferences.h"
#include "toy.h"

namespace esphome::cat_of_the_day {

class CatTile;

// One toy for the whole screen; a tile is a window on it.
class CatOfTheDay : public Component, public tessera::Plugin {
 public:
  void setup() override;
  float get_setup_priority() const override { return setup_priority::DATA; }
  void loop() override;                                   // begins a picture every 250 ms, then a few strips at a time
  void on_standby(bool dark) override { dark_ = dark; }
  void before_update() override;

  Toy &toy() { return toy_; }
  void enter(CatTile *tile);
  void leave(CatTile *tile);

 private:
  struct Kept { int32_t today; uint8_t found[sizeof(Toy::found)]; };   // outlives a restart
  void remember();
  void let_go();
  void start(uint32_t now);

  Toy toy_;
  ESPPreferenceObject kept_;
  tessera::List<CatTile *> tiles_;
  CatTile *painting_{}, *drawn_{};                        // whose picture is being drawn, and whose was last
  uint32_t last_ = 0;
  bool dark_ = false;
};

}  // namespace esphome::cat_of_the_day
