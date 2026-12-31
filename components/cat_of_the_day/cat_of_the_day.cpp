// Cat of the Day on a Tessera screen. This file is all that knows Tessera: it makes the picture's memory, draws the toy
// into it four times a second while its page is on the glass, and hands it the taps. The toy is toy.cpp, its pen draw.cpp.
#include "cat_of_the_day.h"
#include <algorithm>
#include <cstdio>
#include "draw.h"
#include "esphome/core/hal.h"
#include "esphome/core/log.h"
#include "lvgl_private.h"  // lv_image_cache_drop

namespace esphome::cat_of_the_day {

static const char *const TAG = "cat_of_the_day";
static void *work_memory;                                 // draw.cpp's lists, in PSRAM, while there is a tile

static int32_t local_day(uint32_t epoch) {
  const tessera::LocalTime l = tessera::local_time(epoch);
  int y = l.year, m = l.month, d = l.day;
  y -= m <= 2;
  const int era = y / 400, yoe = y - era * 400, doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1;
  return era * 146097 + yoe * 365 + yoe / 4 - yoe / 100 + doy - 719468;
}

class CatTile : public tessera::Tile {
 public:
  explicit CatTile(CatOfTheDay *plugin) : plugin_(plugin) {}
  ~CatTile() override {
    drop();
    plugin_->leave(this);
  }

  void create(const tessera::TileContext &c) override {
    plugin_->enter(this);
    timing_ = c.options["timing"] | true;
    // As large as fits in the shape of the toy's own screen, at most twice its size, in the middle.
    scale_ = std::min({c.width / float(ART_W), c.height / float(ART_H), MAX_SCALE});
    width_ = int(ART_W * scale_), height_ = int(ART_H * scale_);
    x_ = (c.width - width_) / 2, y_ = (c.height - height_) / 2;
    image_ = lv_image_create(c.parent);
    lv_obj_set_pos(image_, x_, y_);
    make();
    draw();
  }

  // Comes once a second, and only while the card is on the glass: that is how the tile knows that it is seen.
  void on_tick(uint32_t epoch) override {
    const uint32_t now = millis();
    if (now - seen_ > 2000) frames_ = 0;                  // back on the glass: time it afresh
    seen_ = now;
    if (epoch) plugin_->toy().setToday(local_day(epoch));
    if (!pixels_ && seen_ - dropped_ > 60000) make();     // an update that did not come to its end
  }
  bool seen(uint32_t now) const { return pixels_ && now - seen_ < 1500; }

  void on_tap() override {
    const tessera::Point at = tessera::tap_point();
    if (at.x >= 0 && pixels_) plugin_->toy().tap((at.x - x_) / scale_, (at.y - y_) / scale_);
  }
  // Pets may follow each other at once: seven quick ones are a bite.
  bool tap_repeats() override { return true; }

  void draw() {
    if (!pixels_ || !work_memory) return;
    const uint32_t from = micros();
    beginFrame(width_, height_, scale_);
    plugin_->toy().draw(timing_ ? note_ : nullptr);
    paint(pixels_);
    lv_obj_invalidate(image_);
    measure((micros() - from) / 1000.0f);
  }

  void drop() {
    if (!pixels_) return;
    lv_obj_add_flag(image_, LV_OBJ_FLAG_HIDDEN);
    lv_image_cache_drop(&picture_);
    roomy::release(pixels_);
    pixels_ = nullptr;
    dropped_ = millis();
  }

 private:
  void make() {
    const size_t bytes = size_t(width_) * height_ * 2;
    if (width_ < 1 || height_ < 1 || !work_memory) return;
    pixels_ = static_cast<uint16_t *>(roomy::allocate(bytes));
    if (!pixels_) {
      ESP_LOGE(TAG, "No memory for a picture of %d x %d", width_, height_);
      dropped_ = millis();
      return;
    }
    std::fill_n(pixels_, size_t(width_) * height_, uint16_t(0));
    picture_.header.magic = LV_IMAGE_HEADER_MAGIC;
    picture_.header.cf = LV_COLOR_FORMAT_RGB565;
    picture_.header.w = width_;
    picture_.header.h = height_;
    picture_.header.stride = width_ * 2;
    picture_.data_size = bytes;
    picture_.data = reinterpret_cast<const uint8_t *>(pixels_);
    lv_image_set_src(image_, &picture_);
    lv_obj_remove_flag(image_, LV_OBJ_FLAG_HIDDEN);
    ESP_LOGI(TAG, "Picture %d x %d", width_, height_);
  }

  // What this test is for: how long the toy's own drawing holds the screen's loop, and how often it comes. What LVGL then
  // takes to put the picture on the glass is not in it.
  void measure(float ms) {
    const uint32_t now = millis();
    if (!frames_) since_ = now, sum_ = 0, worst_ = 0;
    sum_ += ms, worst_ = std::max(worst_, ms);
    if (++frames_ <= 20) return;                          // about five seconds
    const float span = (now - since_) / 1000.0f, average = sum_ / frames_;
    snprintf(note_, sizeof note_, "%.0f ms, worst %.0f, %.1f a second", average, worst_, (frames_ - 1) / span);
    const DrawStats s = drawStats();
    ESP_LOGI(TAG, "Drawing %s%s", note_, s.overflow ? ", DRAWING LIST FULL" : "");
    frames_ = 0;
  }

  CatOfTheDay *plugin_;
  lv_obj_t *image_{};
  lv_image_dsc_t picture_{};
  uint16_t *pixels_{};
  int width_ = 0, height_ = 0, x_ = 0, y_ = 0, frames_ = 0;
  float scale_ = 1, sum_ = 0, worst_ = 0;
  uint32_t seen_ = 0, dropped_ = 0, since_ = 0;
  bool timing_ = true;
  char note_[48] = "";
};

void CatOfTheDay::setup() {
  add_tile("toy", [this]() { return new CatTile(this); });
}

void CatOfTheDay::enter(CatTile *tile) {
  if (!work_memory) {
    work_memory = roomy::allocate(workBytes());
    if (work_memory) useWork(work_memory);
    else ESP_LOGE(TAG, "No memory to draw in");
  }
  tiles_.push_back(tile);
}

void CatOfTheDay::leave(CatTile *tile) {
  tiles_.erase(std::remove(tiles_.begin(), tiles_.end(), tile), tiles_.end());
  if (!tiles_.empty() || !work_memory) return;
  useWork(nullptr);
  roomy::release(work_memory);
  work_memory = nullptr;
}

void CatOfTheDay::on_interval(uint32_t now) {
  const float dt = std::min((now - last_) / 1000.0f, 0.5f);
  last_ = now;
  if (dark_) return;
  bool moved = false;
  for (CatTile *tile : tiles_) {
    if (!tile->seen(now)) continue;
    if (!moved) toy_.tick(dt), moved = true;
    tile->draw();
  }
}

void CatOfTheDay::before_update() {
  for (CatTile *tile : tiles_) tile->drop();
}

}  // namespace esphome::cat_of_the_day
