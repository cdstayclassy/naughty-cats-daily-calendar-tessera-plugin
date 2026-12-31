// Cat of the Day on a Tessera screen. This file is all that knows Tessera: it makes the picture's memory, draws the toy
// into it four times a second while its page is on the glass, and hands it the taps. The toy is toy.cpp, its pen draw.cpp.
//
// The screen draws, takes taps and runs this in one loop, so a picture is not drawn in one go. on_interval() records it,
// and each pass of loop() paints strips for SLICE_MS at most. A strip is painted in the chip's own fast memory and then
// copied to a picture in PSRAM that nobody sees yet; the last strip puts that picture on the glass in one step.
#include "cat_of_the_day.h"
#include <algorithm>
#include <cstdio>
#include <cstring>
#include "draw.h"
#include "esphome/core/hal.h"
#include "esphome/core/log.h"
#include "lvgl_private.h"  // lv_image_cache_drop

namespace esphome::cat_of_the_day {

static const char *const TAG = "cat_of_the_day";
static constexpr int STRIP_ROWS = 8;
static constexpr size_t STRIP_BYTES = size_t(ART_W * MAX_SCALE) * STRIP_ROWS * 2;   // 10 KB
static constexpr uint32_t SLICE_MS = 15;                  // then the screen gets its turn; a strip more may run over it
static constexpr size_t KEEP_FREE = 32 * 1024;            // of the chip's own memory, which Wi-Fi needs
static void *work_memory, *fast_memory;                   // draw.cpp's lists in PSRAM, and its strip, while there is a tile
static uint16_t *strip;                                   // in fast_memory, after draw.cpp's row

// Inside the chip where that leaves enough for the rest of the screen, else in PSRAM: slower, and the same picture.
static void *fast(size_t bytes) {
#ifdef USE_ESP32
  const size_t free = heap_caps_get_free_size(MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
  void *p = free >= bytes + KEEP_FREE ? heap_caps_malloc(bytes, MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT) : nullptr;
  ESP_LOGI(TAG, "Strips in %s memory (%u bytes, %u were free in the chip)", p ? "the chip's own" : "PSRAM, slower:", unsigned(bytes), unsigned(free));
  if (p) return p;
#endif
  return roomy::allocate(bytes);
}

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
  }

  // Comes once a second, and only while the card is on the glass: that is how the tile knows that it is seen.
  void on_tick(uint32_t epoch) override {
    const uint32_t now = millis();
    if (now - seen_ > 2000) frames_ = 0, hold_ = 0;                  // back on the glass: time it afresh
    seen_ = now;
    if (epoch) plugin_->toy().setToday(local_day(epoch));
    if (!pixels_ && seen_ - dropped_ > 60000) make();     // an update that did not come to its end
  }
  bool seen(uint32_t now) const { return pixels_ && now - seen_ < 1500; }
  uint32_t seen_at() const { return seen_; }

  void on_tap() override {
    const tessera::Point at = tessera::tap_point();
    if (at.x >= 0 && pixels_) plugin_->toy().tap((at.x - x_) / scale_, (at.y - y_) / scale_);
  }
  // Pets may follow each other at once: seven quick ones are a bite.
  bool tap_repeats() override { return true; }

  // Records the picture as the toy is now; paint() then draws it.
  void begin() {
    const uint32_t from = micros();
    beginFrame(width_, height_, scale_);
    plugin_->toy().draw(timing_ ? note_ : nullptr);
    row_ = 0;
    spent_ = 0;
    held(from);
  }
  // Strips for SLICE_MS. True when the picture is done and on the glass.
  bool paint() {
    const uint32_t from = micros();
    uint16_t *const to = back_ ? back_ : pixels_;
    do {
      const int rows = std::min(STRIP_ROWS, height_ - row_);
      paintRows(row_, rows, strip);
      memcpy(to + size_t(row_) * width_, strip, size_t(rows) * width_ * 2);
      row_ += rows;
    } while (row_ < height_ && micros() - from < SLICE_MS * 1000);
    const bool done = row_ >= height_;
    if (done) {
      if (back_) {
        std::swap(pixels_, back_);
        lv_image_cache_drop(&picture_);
        picture_.data = reinterpret_cast<const uint8_t *>(pixels_);
      }
      lv_obj_remove_flag(image_, LV_OBJ_FLAG_HIDDEN);     // hidden until its first picture
      lv_obj_invalidate(image_);
    }
    held(from);
    if (done) measure();
    return done;
  }

  void drop() {
    if (!pixels_) return;
    lv_obj_add_flag(image_, LV_OBJ_FLAG_HIDDEN);
    lv_image_cache_drop(&picture_);
    roomy::release(pixels_);
    roomy::release(back_);
    pixels_ = back_ = nullptr;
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
    back_ = static_cast<uint16_t *>(roomy::allocate(bytes));   // without it a half-drawn picture may show for a moment
    std::fill_n(pixels_, size_t(width_) * height_, uint16_t(0));
    picture_.header.magic = LV_IMAGE_HEADER_MAGIC;
    picture_.header.cf = LV_COLOR_FORMAT_RGB565;
    picture_.header.w = width_;
    picture_.header.h = height_;
    picture_.header.stride = width_ * 2;
    picture_.data_size = bytes;
    picture_.data = reinterpret_cast<const uint8_t *>(pixels_);
    lv_image_set_src(image_, &picture_);
    lv_obj_add_flag(image_, LV_OBJ_FLAG_HIDDEN);
    ESP_LOGI(TAG, "Picture %d x %d%s", width_, height_, back_ ? "" : ", no memory for a second one");
  }

  // What this test is for: how much time a picture takes in all, the longest it held the screen's loop in one go, and how
  // often one comes. What LVGL then takes to put the picture on the glass is not in it.
  void held(uint32_t from) {
    const float ms = (micros() - from) / 1000.0f;
    spent_ += ms, hold_ = std::max(hold_, ms);
  }
  void measure() {
    const uint32_t now = millis();
    if (!frames_) since_ = now, sum_ = 0;
    sum_ += spent_;
    if (++frames_ <= 20) return;                          // about five seconds
    snprintf(note_, sizeof note_, "%.0f ms, longest hold %.0f, %.1f a second", sum_ / frames_, hold_, (frames_ - 1) * 1000.0f / (now - since_));
    ESP_LOGI(TAG, "Drawing %s%s", note_, drawStats().overflow ? ", DRAWING LIST FULL" : "");
    frames_ = 0;
    hold_ = 0;
  }

  CatOfTheDay *plugin_;
  lv_obj_t *image_{};
  lv_image_dsc_t picture_{};
  uint16_t *pixels_{}, *back_{};                          // on the glass, and being drawn
  int width_ = 0, height_ = 0, x_ = 0, y_ = 0, row_ = 0, frames_ = 0;
  float scale_ = 1, sum_ = 0, spent_ = 0, hold_ = 0;
  uint32_t seen_ = 0, dropped_ = 0, since_ = 0;
  bool timing_ = true;
  char note_[64] = "";
};

void CatOfTheDay::setup() {
  add_tile("toy", [this]() { return new CatTile(this); });
}

void CatOfTheDay::enter(CatTile *tile) {
  if (!work_memory) {
    work_memory = roomy::allocate(workBytes());
    fast_memory = fast(rowBytes() + STRIP_BYTES);
    if (work_memory && fast_memory) {
      useWork(work_memory, fast_memory);
      strip = reinterpret_cast<uint16_t *>(static_cast<uint8_t *>(fast_memory) + rowBytes());
    } else {
      ESP_LOGE(TAG, "No memory to draw in");
      let_go();
    }
  }
  tiles_.push_back(tile);
}

void CatOfTheDay::leave(CatTile *tile) {
  if (painting_ == tile) painting_ = nullptr;
  tiles_.erase(std::remove(tiles_.begin(), tiles_.end(), tile), tiles_.end());
  if (tiles_.empty()) let_go();
}

void CatOfTheDay::let_go() {
  useWork(nullptr, nullptr);
  if (work_memory) roomy::release(work_memory);
  if (fast_memory) roomy::release(fast_memory);
  work_memory = fast_memory = nullptr;
  strip = nullptr;
}

void CatOfTheDay::on_interval(uint32_t now) {
  if (dark_ || painting_) return;                         // a picture that is late is finished first
  // A tile takes the whole page, so one is on the glass: the one that heard its tick last.
  CatTile *front = nullptr;
  for (CatTile *tile : tiles_)
    if (tile->seen(now) && (!front || int32_t(tile->seen_at() - front->seen_at()) > 0)) front = tile;
  const float dt = std::min((now - last_) / 1000.0f, 0.5f);
  last_ = now;
  if (!front || !work_memory) return;
  toy_.tick(dt);
  front->begin();
  painting_ = front;
}

void CatOfTheDay::loop() {
  if (painting_ && painting_->paint()) painting_ = nullptr;
}

void CatOfTheDay::before_update() {
  painting_ = nullptr;
  for (CatTile *tile : tiles_) tile->drop();
}

}  // namespace esphome::cat_of_the_day
