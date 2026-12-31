// The toy's own shape renderer (firmware/CatOfTheDay/draw.h), for a picture of any size. Shapes are written for a
// 320 x 240 picture and scaled as they are recorded, so their edges stay sharp. No LVGL and no Tessera in here.
#pragma once
#include <math.h>
#include <stddef.h>
#include <stdint.h>

namespace esphome::cat_of_the_day {

constexpr int ART_W = 320, ART_H = 240;                   // what the art is drawn for
constexpr float MAX_SCALE = 2;                            // 640 x 480
using Color = uint32_t;                                   // 0xAARRGGBB
constexpr Color rgb(uint32_t c) { return 0xFF000000u | c; }

struct Glyph { uint32_t off; uint16_t adv; uint8_t w, h; int8_t x, y; };   // adv in 1/16 px
struct Font { const Glyph *g; const uint8_t *bits; };     // ASCII 32..126, 4 bits per pixel
extern const Font F10, F11, F12, F13, F13B, F15, F16, F17, F22, F27, F40;

struct ShapeData {
  enum Kind : uint8_t { ELLIPSE, POLY, LINE, RRECT } kind;
  uint8_t n;          // points in a POLY
  float w;            // stroke width of a LINE
  float v[20];
};
// A shape is 88 bytes and a cat has dozens, too many for the loop's stack: they live in the work memory, and what is
// passed around is a pointer. One stays valid for the frame it was made in.
using Shape = const ShapeData *;
ShapeData *newShape(ShapeData::Kind kind, int n, float w);
inline Shape E(float x, float y, float rx, float ry, float r = 0) { ShapeData *s = newShape(ShapeData::ELLIPSE, 0, 0); s->v[0] = x; s->v[1] = y; s->v[2] = rx; s->v[3] = ry; s->v[4] = r; return s; }
inline Shape E(float x, float y, float r) { return E(x, y, r, r); }
inline Shape L(float w, float x, float y, float cx, float cy, float x2, float y2) { ShapeData *s = newShape(ShapeData::LINE, 0, w); s->v[0] = x; s->v[1] = y; s->v[2] = cx; s->v[3] = cy; s->v[4] = x2; s->v[5] = y2; return s; }
inline Shape B(float x, float y, float w, float h, float r = 0) { ShapeData *s = newShape(ShapeData::RRECT, 0, 0); s->v[0] = x; s->v[1] = y; s->v[2] = w; s->v[3] = h; s->v[4] = r; return s; }
template <class... A> Shape T(A... a) {
  static_assert(sizeof...(A) % 2 == 0 && sizeof...(A) <= 20, "x,y pairs");
  ShapeData *s = newShape(ShapeData::POLY, sizeof...(A) / 2, 0); int i = 0; ((s->v[i++] = float(a)), ...); return s;
}

void putN(Color c, const Shape *s, int n, float grow = 0);
void blobN(Color c, const Shape *s, int n);               // same, with an ink outline
template <class... S> void put(Color c, S... s) { const Shape a[] = {s...}; putN(c, a, sizeof...(S)); }
template <class... S> void blob(Color c, S... s) { const Shape a[] = {s...}; blobN(c, a, sizeof...(S)); }
void ring(Color c, float x, float y, float r, float w);
void rect(float x, float y, float w, float h, Color c);   // straight, not turned by at()

void beginClip(Shape convex);
void endClip();
template <class F> void inside(Shape s, F f) { beginClip(s); f(); endClip(); }

void pushAt(float x, float y, float sx, float sy, float rot);
void popAt();
template <class F> void at(float x, float y, float sx, float sy, float rot, F f) { pushAt(x, y, sx, sy, rot); f(); popAt(); }

enum Align : uint8_t { LEFT, CENTER };
float textWidth(const char *s, const Font &f, int len = -1);
void text(const char *s, float x, float y, const Font &f, Color c, Align a = LEFT, int len = -1);

size_t workBytes();                                       // the memory a frame is recorded in
size_t rowBytes();                                        // and a little that every pixel passes through: fast memory
void useWork(void *memory, void *row);                    // give it that much, or nullptr to take it away
void beginFrame(int width, int height, float scale);      // the picture's pixels, and pixels per art unit
struct Span {                                             // pixels of a row, inclusive
  int16_t x0 = 32767, x1 = -1;
  bool empty() const { return x1 < x0; }
  void add(int a, int b) { if (a < x0) x0 = a; if (b > x1) x1 = b; }
};
void changes(Span *strips, int rows);                     // per `rows` rows, where this frame differs from the one before it
// Rows y0.. of the recorded picture, from x0 to x1. `out` is that many whole rows; RGB565, native byte order.
void paintRows(int y0, int rows, int x0, int x1, uint16_t *out);
struct DrawStats { int cmds, pts, shapes; bool overflow; };
DrawStats drawStats();

}  // namespace esphome::cat_of_the_day
