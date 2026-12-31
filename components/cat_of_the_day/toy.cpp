// The cats, antics and Cat-alog are the toy's own: firmware/CatOfTheDay. It draws 25 pictures a second, this four, so here
// shakes and running legs are slower, the box opens slower, and its rays stand still.
#include "toy.h"
#include "draw.h"
#include <stdio.h>
#include <string.h>
#include <initializer_list>

namespace esphome::cat_of_the_day {

static const Color INK = rgb(0x2b1a24), PINK = rgb(0xf58fa0), WHITE = rgb(0xffffff), RED = rgb(0xe8436a), CREAM = rgb(0xfff5df);
static const float TAU = 6.2831853f;
static float clampf(float v, float a = 0, float b = 1) { return v < a ? a : v > b ? b : v; }
static float seg(float t, float a, float b) { return clampf((t - a) / (b - a)); }
static float mix(float a, float b, float k) { return a + (b - a) * k; }
static float ease(float k) { return k * k * (3 - 2 * k); }

/* ---------- What a cat is made of ---------- */
const Coat COATS[12] = {
  {"orange tabby", 0xf2933a, 0xc9651b, 0, 0x8fd14f, Coat::TABBY}, {"grey tabby", 0x9aa3ad, 0x5f6873, 0, 0xffd23f, Coat::TABBY},
  {"brown tabby", 0xb5834f, 0x6d4526, 0, 0x9ddb57, Coat::TABBY}, {"tuxedo", 0x4a4458, 0xffffff, 0, 0xffd23f, Coat::TUX},
  {"orange and white", 0xf2933a, 0xffffff, 0, 0x7ecbf0, Coat::TUX}, {"grey and white", 0x8e98a8, 0xffffff, 0, 0x8fd14f, Coat::TUX},
  {"calico", 0xfff6e8, 0xef8a35, 0x4a3a3d, 0x8fd14f, Coat::PATCH}, {"cow cat", 0xfbfbfb, 0x3d3947, 0x3d3947, 0x7ecbf0, Coat::PATCH},
  {"siamese", 0xf3dfbf, 0x6b4a3c, 0, 0x5bb8f5, Coat::MASK}, {"black", 0x4b4559, 0x4b4559, 0, 0xffe14a, Coat::PLAIN},
  {"white", 0xfffaf0, 0xfffaf0, 0, 0x5bb8f5, Coat::PLAIN}, {"cream", 0xf8d9a0, 0xe0ae62, 0, 0xe9963a, Coat::TABBY}};
static const char *TITLES[] = {"Sir", "Lady", "Captain", "Professor", "Baby", "Big", "Tiny", "Doctor", "Princess", "Mister", "Queen", "Agent"};
static const char *NAMES[] = {"Biscuit", "Noodle", "Pickles", "Waffles", "Beans", "Meatball", "Toast", "Nugget", "Pudding", "Mittens", "Dumpling", "Sprinkles", "Tater Tot", "Muffin", "Pancake", "Wiggles", "Burrito", "Gravy", "Cheddar", "Socks"};

/* ---------- The cat ---------- */
enum Eyes : uint8_t { OPEN, SHUT, HAPPY, DIZZY, WIDE, HALF };
enum Mouth : uint8_t { CALM, OH, BITE, YELL };
struct O { Eyes eyes = OPEN; float lx = 0, ly = 0, tilt = 0; bool flat = false; Mouth mouth = CALM; float sq = 1; bool puff = false, up = false, still = false, flip = false; float run = 0, rot = 0; bool cross = false; };
static bool purr; static float now;

static void head(float x, float y, float s, const Coat &c, const O &o = O()) {
  at(x, y, s, s, o.tilt, [&] {
    float fl = o.flat ? 12 : 0; bool m = c.p == Coat::MASK, blk = c.a == 0x4b4559; Color a = rgb(c.a), b = rgb(c.b), d = rgb(c.d);
    Shape h = E(0, 0, 27, 21), el = T(-25, -4, -23 - fl / 2, -32 + fl, -6, -18), er = T(25, -4, 23 + fl / 2, -32 + fl, 6, -18);
    blob(m ? b : a, el, er); blob(a, h); if (!m) put(a, el, er);
    put(PINK, T(-21, -13, -20 - fl / 2, -26 + fl, -11, -18), T(21, -13, 20 + fl / 2, -26 + fl, 11, -18));
    inside(h, [&] {
      if (c.p == Coat::TABBY) {
        put(b, L(3.5, 0, -22, 0, -18, 0, -12), L(3.5, -8, -22, -7, -18, -6, -14), L(3.5, 8, -22, 7, -18, 6, -14));
        for (int k = -1; k < 2; k += 2) put(b, L(3, k * 28, 3, k * 24, 4, k * 20, 4), L(3, k * 28, 10, k * 24, 10, k * 20, 9));
      }
      if (c.p == Coat::TUX) put(b, E(0, 13, 17, 12), T(0, -16, -6, 8, 6, 8));
      if (c.p == Coat::PATCH) { put(b, E(-19, -12, 15)); put(d, E(21, -13, 12, 13)); }
      if (m) put(b, E(0, 7, 16, 14));
    });
    Eyes e = purr ? HAPPY : o.eyes; if (e == OPEN && fmodf(now, 3.7f) < .13f) e = SHUT;
    for (int k = -1; k < 2; k += 2) {
      float X = k * 11.5f, Y = -1, lx = (o.cross ? -k : o.lx) * 2.6f, ly = o.ly * 2.6f;
      if (e == HAPPY) put(m || blk || c.a == 0x4a4458 ? WHITE : INK, L(2.6, X - 5, Y + 2, X, Y - 6, X + 5, Y + 2));
      else if (e == SHUT) put(INK, L(2.6, X - 5, Y, X, Y + 3, X + 5, Y));
      else if (e == DIZZY) put(INK, L(2.6, X - 4, Y - 4, X, Y, X + 4, Y + 4), L(2.6, X + 4, Y - 4, X, Y, X - 4, Y + 4));
      else {
        bool w = e == WIDE; float R = w ? 8.5 : 6.8;
        put(INK, E(X, Y, R + 1.6f)); put(w ? WHITE : rgb(c.e), E(X, Y, R));
        put(INK, E(X + lx, Y + ly, w ? 3 : 2.9, w ? 3 : 4.9)); if (!w) put(WHITE, E(X + lx + 1.6f, Y + ly - 2.4f, 1.4));
        if (e == HALF) inside(E(X, Y, R + 1.6f), [&] { put(a, B(X - 10, Y - 11, 20, 9.5)); put(INK, L(2.4, X - 9, Y - 1.5f, X, Y - 1.5f, X + 9, Y - 1.5f)); });
      }
    }
    Color mc = m || blk ? WHITE : INK;
    if (o.mouth == BITE) { put(INK, E(0, 14, 11, 8)); put(RED, E(0, 18, 6, 3)); put(WHITE, T(-8, 8.5, -3, 8, -5.5, 15), T(8, 8.5, 3, 8, 5.5, 15)); }
    else if (o.mouth == YELL && !purr) { put(INK, E(0, 13, 9, 7.5)); put(RED, E(0, 17, 5, 3)); }
    else if (o.mouth == OH && !purr) put(INK, E(0, 13, 3.8, 4.6));
    else put(mc, L(1.8, 0, 9, -1, 13, -5.5, 11.5), L(1.8, 0, 9, 1, 13, 5.5, 11.5));
    put(PINK, T(-3.4, 5.5, 3.4, 5.5, 0, 9.2));
    for (int k = -1; k < 2; k += 2) put(m || blk ? rgb(0xd9cfd6) : INK, L(1, k * 17, 8, k * 26, 6, k * 35, 5), L(1, k * 17, 11, k * 26, 12, k * 34, 14));
  });
}
static Color limb(const Coat &c) { return rgb(c.p == Coat::MASK ? c.b : c.a); }
static Color toe(const Coat &c) { return c.p == Coat::TUX ? WHITE : limb(c); }
static void sit(float x, float y, float s, const Coat &c, const O &o = O()) {
  at(x, y, s * o.sq, s / o.sq, o.rot, [&] {
    float w = sinf(now * (o.puff ? 22 : 2.4f)) * (o.puff ? 2 : 7); Shape body = E(0, -27, 21, 26); Color b = rgb(c.b);
    blob(limb(c), o.puff ? L(17, 14, -10, 38, -12, 37 + w, -46) : L(9, 14, -6, 42, 0, 41 + w, -24));
    blob(rgb(c.a), E(-14, -11, 13, 11), E(14, -11, 13, 11), body);
    inside(body, [&] {
      if (c.p == Coat::TABBY) for (int k = -1; k < 2; k += 2) put(b, L(4, k * 24, -34, k * 16, -32, k * 12, -34), L(4, k * 24, -24, k * 16, -22, k * 12, -24));
      if (c.p == Coat::TUX) put(b, E(0, -32, 12, 19));
      if (c.p == Coat::PATCH) { put(b, E(16, -22, 11, 13)); put(rgb(c.d), E(-20, -36, 10)); }
    });
    if (o.puff) for (int k = -1; k < 2; k += 2) for (int i = 0; i < 3; i++) put(INK, L(2, k * 20, -18 - i * 9, k * 24, -19 - i * 9, k * 28, -21 - i * 9));
    if (o.up) for (int k = -1; k < 2; k += 2) blob(limb(c), L(10, k * 13, -42, k * 24, -66, k * 3, -98 - k * 5));
    blob(toe(c), E(-8, -3, 8, 5), E(8, -3, 8, 5));
    head(0, -60, 1, c, o);
  });
}
static void side(float x, float y, float s, float dir, const Coat &c, const O &o = O()) {
  at(x, y, s * dir, s * (o.flip ? -1 : 1), o.rot, [&] {
    float P = o.run, st = o.still ? 0 : 15; Shape body = E(0, -27, 33, 15); Color b = rgb(c.b);
    auto leg = [&](float X, float k) { return L(9, X, -20, X + sinf(P + k) * st * .3f, -10, X + sinf(P + k) * st, -4 - fmaxf(0, cosf(P + k)) * (o.still ? 0 : 7)); };
    blob(limb(c), L(8, -28, -32, -48, -34, -50, -58 + sinf(now * 5) * 5));
    blob(limb(c), leg(-18, 2.4), leg(20, .6));
    blob(rgb(c.a), body);
    inside(body, [&] {
      if (c.p == Coat::TABBY) for (int X : {-18, -7, 4, 15}) put(b, L(4, X, -44, X + 3, -36, X, -30));
      if (c.p == Coat::TUX) put(b, E(8, -13, 24, 7));
      if (c.p == Coat::PATCH) { put(b, E(-14, -36, 13, 11)); put(rgb(c.d), E(10, -34, 9)); }
    });
    blob(toe(c), leg(-24, 0), leg(26, 3));
    head(34, -45, .82, c, o);
  });
}

/* ---------- Rooms ---------- */
static void room(uint32_t w, uint32_t f) { rect(0, 0, 320, 188, rgb(w)); rect(0, 158, 320, 30, rgb(f)); rect(0, 153, 320, 5, CREAM); }
static void frame(float x, float y) {
  blob(rgb(0xa5613a), B(x, y, 44, 36, 2)); put(rgb(0xbfe6ee), B(x + 5, y + 5, 34, 26));
  put(rgb(0xf7a23b), E(x + 22, y + 20, 9, 4), T(x + 29, y + 20, x + 37, y + 14, x + 37, y + 26)); put(INK, E(x + 17, y + 19, 1.3));
}
static void window(float x, float y, uint32_t sky) { blob(CREAM, B(x, y, 64, 62, 3)); put(rgb(sky), B(x + 5, y + 5, 25, 24), B(x + 34, y + 5, 25, 24), B(x + 5, y + 33, 25, 24), B(x + 34, y + 33, 25, 24)); }
static void shadow(float x, float y, float r) { put(0x33000000, E(x, y, r, 5)); }

/* ---------- Antics: each is a function of time ---------- */
static void cup(float t, const Coat &c) {
  room(0xffd9c2, 0xc98d5e); window(20, 18, 0x9bdcf2);
  float n = ease(seg(t, 1.4, 1.8)) * .33f + ease(seg(t, 2.7, 3.1)) * .33f + ease(seg(t, 3.9, 4.3)) * .34f, X = mix(184, 247, n), push = 0;
  const float W[3][2] = {{1.1, 2.1}, {2.4, 3.4}, {3.6, 4.7}};
  for (auto &w : W) push = fmaxf(push, fminf(seg(t, w[0], w[0] + .35f), 1 - seg(t, w[1] - .35f, w[1])));
  blob(rgb(0x8a4f35), B(22, 124, 12, 70), B(206, 124, 12, 70)); blob(rgb(0xb56b45), B(-6, 114, 246, 13, 4));
  O o; o.eyes = t > 5 ? HALF : OPEN; o.lx = t > 1.1f && t < 1.5f; o.tilt = t > 5 ? .1 : 0; sit(118, 115, 1, c, o);
  float f = seg(t, 4.3, 4.85), Y = 113 + f * f * 62; const Color BLUE = rgb(0x4fb3d9);
  if (f < 1) at(X, Y - 11, 1, 1, f * 2.4f, [&] { blob(BLUE, L(4, 9, -4, 18, 0, 9, 6), B(-10, -11, 20, 22, 3)); put(WHITE, B(-10, -4, 20, 4)); });
  else {
    float k = seg(t, 4.85, 5.15);
    for (int i = 0; i < 7; i++) { float d = (i - 3) * 10 * k; blob(i % 2 ? BLUE : WHITE, T(262 + d - 5, 180, 262 + d + 5, 179, 262 + d + (i % 3 - 1) * 3, 171 - sinf(k * 3.1f) * 18)); }
    if (t < 5.9f) text("CRASH!", 268, 150, F22, RED, CENTER);
  }
  if (push > .02f) {
    float px = mix(130, X - 12, push), py = mix(104, 102, push);
    blob(limb(c), L(11, 128, 78, mix(134, 160, push), mix(90, 78, push), px, py)); blob(toe(c), E(px, py, 8, 7));
  }
}

static void tiny(float t, const Coat &c) {
  room(0xbfe3d8, 0xd9a066); frame(30, 26);
  float d = seg(t, .7, 1.1), wob = t > 1.1f ? sinf((t - 1.1f) * 5) * expf(-(t - 1.1f) * 1.6f) : 0, y = mix(-52, 0, d * d), X = 160 + (t > 3 && t < 5 ? sinf(t * 5) * 2 : 0);
  bool rip = t > 5, eek = rip && t < 6.2f;
  shadow(160, 176, 62);
  at(X, 140 + y, 1 - wob * .1f, 1 + wob * .14f, 0, [&] {
    blob(limb(c), L(10, 50, -8, 86, -10, 82 + sinf(now * 3) * 6, -44));
    Shape b = E(0, -14, 61, 33); blob(rgb(c.a), b);
    inside(b, [&] {
      Color s = rgb(c.b);
      if (c.p == Coat::TABBY) for (int k = -1; k < 2; k += 2) put(s, L(5, k * 60, -22, k * 48, -20, k * 42, -23), L(5, k * 62, -10, k * 50, -8, k * 44, -10));
      if (c.p == Coat::TUX) put(s, E(0, -12, 26, 28));
      if (c.p == Coat::PATCH) { put(s, E(42, -18, 20, 18)); put(rgb(c.d), E(-46, -24, 16, 15)); }
    });
    O o; o.eyes = d < 1 || eek ? WIDE : HAPPY; o.mouth = eek ? OH : CALM; head(0, -50, 1.12, c, o);
  });
  float q = d == 1 ? 2.5 : 0;
  blob(rgb(0xcf9653), T(122, 136, 120.1 - q * .75, 146, 119.5 - q, 156, 121.1 - q * .75, 166, 124, 176, 196, 176, 199.4 + q * .75, 166, 200.5 + q, 156, 199.9 + q * .75, 146, 198, 136));
  put(rgb(0xe8bd7c), B(154, 137, 12, 38)); put(rgb(0x9b6530), L(2, 130, 166, 136, 166, 142, 166), L(2, 130, 161, 134, 161, 138, 161));
  if (rip) { float k = seg(t, 5, 5.3); blob(rgb(0xe0ab68), T(198, 138, 198, 172, mix(200, 238, k), mix(140, 176, k))); put(INK, L(3, 185, 138, 179, 150, 187, 160)); if (eek) text("RRRIP!", 262, 66, F22, RED, CENTER); }
  if (d == 1) blob(toe(c), E(X - 22, 137, 11, 7), E(X + 22, 137, 11, 7));
}
static void dash(float t, float a, float b, float x0, float x1, float y, float s, const Coat &c, bool flip = false) {
  if (t < a || t > b) return;
  float x = mix(x0, x1, seg(t, a, b)), d = x1 > x0 ? 1 : -1, f = flip ? -1 : 1;
  for (int i = 0; i < 4; i++) { float Y = y - f * (10 + i * 11); put(0x99ffffff, L(2.5, x - d * (52 + i * 9), Y, x - d * 80, Y, x - d * (100 + i * 16), Y)); }
  O o; o.run = t * 5.5f; o.eyes = WIDE; o.flip = flip; side(x, y, s, d, c, o);
}
static void zoomies(float t, const Coat &c) {
  room(0x39407a, 0x5a4a80); window(236, 18, 0x1b2150); put(rgb(0xffe98a), E(258, 35, 7));
  blob(WHITE, E(50, 38, 19)); put(INK, L(3, 50, 38, 50, 30, 50, 25), L(3, 50, 38, 56, 38, 60, 38)); text("3 AM", 50, 72, F13B, WHITE, CENTER);
  blob(rgb(0x8b6fb8), E(160, 176, 96, 9));
  dash(t, .3, 1.2, -90, 410, 176, 1, c); dash(t, 1.4, 2.2, 410, -90, 182, 1.15, c); dash(t, 2.4, 3.3, -90, 410, 4, .9, c, true); dash(t, 3.5, 4.2, 410, -90, 170, .9, c);
  if (t > 4.5f) { float k = ease(seg(t, 4.5, 4.9)), x = mix(-60, 160, k); shadow(x, 180, 30); O o; o.eyes = WIDE; o.lx = sinf(t * 5) > 0 ? 1 : -1; o.sq = 1 + (1 - k) * .2f; o.puff = true; sit(x, 180, 1.15, c, o); }
}
static void jump(float t, const Coat &c) {
  room(0xcfe0ff, 0xa9744f); frame(24, 22);
  blob(rgb(0xa5613a), B(214, 72, 120, 11, 3), T(292, 84, 306, 84, 306, 104));
  blob(RED, B(262, 38, 11, 33, 1)); blob(rgb(0xffc13b), B(274, 44, 10, 27, 1)); blob(rgb(0x167a80), B(285, 34, 13, 37, 1));
  blob(rgb(0xe9f4ef), E(236, 60, 12, 11)); put(rgb(0xf7a23b), E(235, 60, 6, 3), T(239, 60, 244, 56, 244, 64));
  O o;
  if (t < 1.7f) { shadow(70, 178, 42); o.still = true; o.eyes = WIDE; o.lx = 1; o.ly = -1; side(70 + sinf(t * 11) * (t > .6f ? 1.8f : 0), 180, 1, 1, c, o); }
  else if (t < 2.25f) { float k = seg(t, 1.7, 2.25); o.run = 1.2; o.rot = -.35f * (1 - k); o.eyes = WIDE; o.mouth = OH; side(mix(70, 180, k), 180 - sinf(k * 2.1f) * 92, 1, 1, c, o); }
  else if (t < 3.6f) {
    float k = seg(t, 2.6, 3.5), Y = mix(92, 150, k * k); o.eyes = DIZZY; o.tilt = .35; o.flat = true;
    head(196, Y, 1.05, c, o); blob(rgb(c.a), E(188, Y + 30, 17, 26, .15)); blob(toe(c), E(208, mix(84, Y + 16, seg(t, 2.6, 2.75)), 8, 7), E(172, Y + 52, 9, 6), E(196, Y + 54, 9, 6)); head(196, Y, 1.05, c, o);
    if (t < 2.9f) text("BONK!", 160, 58, F22, RED, CENTER);
  } else {
    float k = seg(t, 3.6, 3.8); shadow(150, 179, 32); o.sq = mix(1.4, 1, k); o.eyes = t < 4.4f ? WIDE : HALF; o.lx = t > 4.4f && t < 6.5f ? -1 : 0; o.tilt = t > 4.4f ? -.1 : 0; sit(150, 180, 1.1, c, o);
    if (t > 4.8f) { blob(WHITE, B(204, 96, 82, 24, 10)); put(WHITE, T(214, 116, 230, 116, 210, 129)); text("Meant to.", 245, 113, F13B, INK, CENTER); }
  }
}
static void cuke(float t, const Coat &c) {
  room(0xfff0b8, 0x7fb8ad); window(236, 20, 0x9bdcf2);
  put(INK, L(3, 130, 0, 130, 8, 130, 16)); blob(RED, T(116, 14, 144, 14, 160, 34, 100, 34));
  bool sc = t > 3.1f; float up = ease(seg(t, 3.1, 3.4)), x = mix(350, 214, ease(seg(t, .6, 2)));
  shadow(130, 180, sc ? 18 : 32); shadow(x, 181, 34);
  at(x, 170, 1, 1, -.06, [&] { Shape b = B(-34, -9, 68, 18, 9); blob(rgb(0x4f9e3f), b); inside(b, [&] { put(rgb(0x8fd06a), L(3, -26, -3, 0, -5, 26, -3), L(3, -24, 4, 0, 3, 26, 4)); put(rgb(0xd8ec9c), E(-33, 0, 3, 5)); }); });
  O o;
  if (!sc) { o.eyes = t < 2.3f ? HAPPY : t < 2.7f ? OPEN : WIDE; o.lx = t > 2.3f; o.ly = t > 2.3f ? .7 : 0; o.mouth = t > 2.7f ? OH : CALM; sit(130, 180, 1.05, c, o); }
  else { o.eyes = WIDE; o.lx = .7; o.ly = 1; o.mouth = OH; o.puff = o.flat = o.up = true; sit(130 + (up == 1 ? sinf(t * 11) * 1.2f : 0), mix(180, 132, up), 1, c, o); }
  if (t > 3.1f && t < 4.3f) text("NOPE!", 226, 120, F27, RED, CENTER);
}
static void space(float t, const Coat &c) {
  rect(0, 0, 320, 188, rgb(0x1c1a48)); for (int i = 0; i < 46; i++) put(i % 5 ? WHITE : rgb(0xffe98a), E((i * 73) % 320, (i * 47) % 186, i % 4 ? .9 : 1.7));
  blob(rgb(0xe8745a), E(276, 176, 62)); inside(E(276, 176, 62), [&] { put(rgb(0xc4523f), E(250, 150, 14, 8), E(292, 142, 10, 6), E(276, 176, 18, 8)); });
  float x = 138 + sinf(t * TAU / 12) * 14, y = 128 + sinf(t * TAU / 6) * 8, r = sinf(t * TAU / 12) * .35f; const Color SUIT = rgb(0xeef1fa);
  put(rgb(0xd9dff0), L(3, 0, 150, 40, 60, x - 6, y - 24));
  at(x, y, 1, 1, r, [&] {
    blob(limb(c), L(9, 14, 8, 44, 16, 48, -6 + sinf(now * 2) * 6));
    blob(SUIT, L(15, -14, -6, -34, -14, -42, -4 + sinf(t * 3) * 5), L(15, 14, -6, 34, -20, 44, -32 + sinf(t * 3) * 5), L(16, -9, 22, -15, 34, -18, 40), L(16, 9, 22, 15, 34, 20, 38), E(0, 6, 23, 26));
    blob(RED, B(-10, 4, 20, 12, 3)); put(rgb(0xffe14a), E(-4, 10, 2)); put(rgb(0x8fd14f), E(4, 10, 2));
    put(0x66bfe0ff, E(0, -42, 41)); O o; o.lx = 1; o.ly = -.6; head(0, -40, 1, c, o);
    ring(SUIT, 0, -42, 41, 3); put(0xccffffff, L(4, -31, -55, -26, -68, -14, -74));
  });
  at(232 + sinf(t) * 5, 58 + cosf(t) * 6, 1, 1, t * TAU / 12, [&] { blob(rgb(0xffb347), T(11, 0, 24, -10, 24, 10), E(0, 0, 16, 9)); put(INK, E(-8, -2, 1.8)); });
}

#define CAT_OF_THE_DAY_TOY
#include "more_antics.h"
#include "funny_antics.h"

/* ---------- The list. Rare ones have true. ---------- */
struct Antic { const char *name; void (*f)(float, const Coat &); float len; bool rare; const char *say[3]; };
static const Antic ANTICS[] = {
  {"Cup", cup, 9, false, {"The cup was looking at me funny.", "Gravity still works. You are welcome.", "It was my cup. Now it is my floor cup."}},
  {"Tiny box", tiny, 8, false, {"If I fits, I sits. I do not fits.", "This box is exactly my size.", "I am a liquid. Please do not check."}},
  {"Zoomies", zoomies, 7.5, false, {"It is 3 in the morning. TIME TO RUN.", "Nobody is chasing me. I am still winning.", "I pooped and now I must go fast."}},
  {"Missed jump", jump, 9, false, {"I meant to do that.", "The shelf moved. Everyone saw it.", "Ten out of ten. Perfect landing."}},
  {"Cucumber", cuke, 8, false, {"THAT WAS NOT THERE BEFORE.", "I live up here now.", "A snake! A salad snake!"}},
  {"Space cat", space, 12, true, {"One small nap for cat.", "Space has no floor to knock things onto.", "Houston, my dinner is floating."}},
  {"Laptop", laptop, 8, false, {"I am helping you type.", "Your boss says hello back.", "The warm part is mine."}},
  {"Tissue box", tissue, 9, false, {"Fashion is not always easy.", "The box ate my face. I am fine.", "I know exactly where I am going."}},
  {"Tail chase", tail, 8, false, {"There is a snake following me.", "It keeps getting away. Every time.", "Round and round and oh no."}},
  {"Goldfish", bowl, 9, false, {"It is fish TV.", "We are just friends. Honest.", "The snack is fighting back."}},
  {"Toilet paper", paper, 8, false, {"It was too neat. I fixed it.", "One more roll. Then I will stop.", "It snowed in the bathroom."}},
  {"Laser dot", laser, 8.5, false, {"I almost had it.", "The dot must be stopped.", "It was on my head the whole time."}},
  {"Tree", tree, 8, false, {"You brought a tree INSIDE. For me!", "I am the star of this tree.", "The tree attacked first."}},
  {"Robot vacuum", vacuum, 8, false, {"My taxi is here.", "No walking today. I have a driver.", "Floor patrol, reporting in."}},
  {"Pizza", pizza, 10, false, {"You will never prove it.", "There were four when I got here.", "I am watching my figure. It is round."}},
  {"Rude bird", bird, 8, false, {"Open this window. I need to talk to him.", "He started it.", "Ek ek ek means come here."}},
  {"Starving", hungry, 9.5, false, {"I have not eaten in four minutes.", "This bowl is only mostly full.", "Please send help. And tuna."}},
  {"Melting", melt, 9, false, {"I have no bones today.", "Getting down is so much work.", "Now serving: cat soup."}},
  {"The door", door, 8, false, {"I want out. I want in. I want out.", "I only wanted to know that I could.", "Now close it. Now open it."}},
  {"Yarn", yarn, 9, false, {"I am a cat burrito.", "The yarn won this round.", "Send scissors."}},
  {"Selfie", selfie, 8, false, {"Is this thing on?", "How do I turn off the nose?", "No filter needed."}},
  {"Blanket", blanket, 9, false, {"You can not see me. I am a pillow.", "This lump is not a cat.", "Ghosts are real and need snacks."}},
  {"Sneeze", sneeze, 7.5, false, {"Something tickled.", "That was only a small one.", "I was never on that shelf."}},
  {"Butterfly", butterfly, 8, false, {"There is a flappy thing on my face.", "We are best friends now.", "Do not breathe. Do not blink."}},
  {"Piano", piano, 8, false, {"I wrote this one myself.", "This song is called Feet.", "Thank you. I play at 3 AM every night."}},
  {"Mirror", mirror, 8, false, {"Who is that very good looking cat?", "He blinked first.", "There is a cat in the wall."}},
  {"Balloons", balloon, 9, false, {"I regret this.", "Tell my food bowl I love it.", "Up was easy. Down was fast."}},
  {"Bath", bath, 8, false, {"I will remember this.", "I was already clean.", "The duck is enjoying it. I am not."}},
  {"Plant", plant, 8, false, {"I ordered the salad.", "The plant fights dirty.", "It was only a little bite."}},
  {"Toast", toast, 8, true, {"I am a loaf. This is my home.", "Golden brown on both sides.", "Breakfast is purring."}},
  {"Super cat", hero, 8, true, {"Someone opened a can of tuna!", "Saving the city after my nap.", "It is a bird. It is a plane. It is hungry."}},
  {"DJ cat", dj, 8, true, {"Put your paws in the air.", "This one goes out to the tuna.", "Drop the bass. And the cup."}},
  {"Wizard cat", wizard, 10, true, {"Abra-ca-tuna!", "I cast summon dinner.", "I studied magic for nine lives."}},
  {"Video call", meeting, 8, false, {"This meeting could have been a nap.", "I have nothing to add. Mlem.", "Kevin forgot his camera was on."}},
  {"Midnight snack", fridge, 8, false, {"I heard a noise. It was me, eating.", "The fish asked me to come.", "This is a dream. Go back to bed."}},
  {"The cone", cone, 8, false, {"I can hear the moon.", "It is not a cone. It is a satellite dish.", "The vet gave me free TV."}},
  {"Hairball", hairball, 8.5, false, {"I made this myself.", "Do not wear the left shoe.", "Better out than in."}},
  {"The toot", toot, 8, false, {"Who did that?!", "Something behind me went off.", "My own bottom scared me."}},
  {"Litter box", litter, 8.5, false, {"A cat needs five minutes of peace.", "Please knock next time.", "I am in a meeting."}},
  {"Box car", boxcar, 8, false, {"It has zero wheels in real life.", "I do not have a license. Or thumbs.", "Beep beep, I am late for dinner."}},
  {"Gym day", gym, 8.5, false, {"Those are donuts, by the way.", "I lift. Once.", "My muscles are under the fluff."}},
  {"Dog bed", dogbed, 8, false, {"I found this bed. It is mine now.", "He said I could. He did not say no.", "The dog fits fine."}},
  {"Bubble gum", gum, 8, false, {"I have made a face balloon.", "Do not chew and purr.", "It is in my whiskers forever."}},
  {"Dominoes", domino, 8.5, false, {"What goes around comes around.", "I planned all of it but the end.", "Nothing can go wrong."}},
  {"The fan", fan, 8, false, {"I am a robot. AaAaAaA.", "Best hair day ever.", "I turned it up to eleven."}},
  {"Sleepy prank", prank, 9.5, false, {"I slept great. Why is everyone laughing?", "The mouse is an artist.", "Never nap near a mouse."}},
  {"Secret disguise", disguise, 8, false, {"Hello, fellow humans.", "My name is Steve. I pay taxes.", "Nobody suspects a thing."}},
  {"Snow cat", snowcat, 8.5, false, {"This snowman has whiskers.", "Hide and seek champion.", "My nose is not a carrot."}},
  {"Toe attack", toes, 8.5, false, {"There were ten of them. I was brave.", "The blanket monsters are back.", "You are welcome. Sleep well."}},
  {"Spaghetti", spaghetti, 8.5, false, {"It is one very long noodle.", "I do not need a fork.", "The sauce is part of my look."}},
  {"Wet floor", wetfloor, 8.5, false, {"I can not read signs.", "I did that on purpose. Both ways.", "Who needs skates?"}},
  {"Potato contest", potato, 9, false, {"The potato never blinks.", "He is very good at this.", "I have been training for weeks."}},
  {"Homework", homework, 8.5, false, {"I got an A. It was tasty.", "Math is my favorite flavor.", "The answer to 9 - 2 is fish."}},
  {"Cat in a jar", jar, 8.5, false, {"Cats are a liquid. This is proof.", "Best before dinner time.", "I fit. I told you I would fit."}},
  {"Pirate cat", pirate, 9, true, {"X marks the food bowl.", "Captain of the bath tub.", "Walk the plank. Then feed me."}},
  {"Ninja cat", ninja, 9, true, {"You can not see me. I am a shadow.", "Silent. Deadly. Hungry.", "I trained with a very old mouse."}},
  {"Dino cat", dino, 9, true, {"I am a T-Rex. A tea-purr-ex.", "This city has no tuna. Smash.", "My arms are short but my rage is big."}},
  {"Purrmaid", mermaid, 8, true, {"I hate water. But look at this tail!", "Half fish. I am my own snack.", "Under the sea, where the food is."}},
  {"King cat", king, 9, true, {"Bow. Lower. Now scratch my ears.", "I have always been in charge.", "By royal order, no more baths."}},
  {"Alien ride", ufo, 9, true, {"They came for the cat. Big mistake.", "I have a spaceship now.", "Take me to your feeder."}}};
const int ANTIC_COUNT = sizeof ANTICS / sizeof ANTICS[0];
const char *anticName(int i) { return ANTICS[i].name; }

/* ---------- Today's cat ---------- */
static const float OPENING = 1.6;
struct Rng {
  uint32_t s;
  uint32_t next() { s += 0x6D2B79F5u; uint32_t t = (s ^ s >> 15) * (1 | s); t = (t + (t ^ t >> 7) * (61 | t)) ^ t; return t ^ t >> 14; }
  int below(int n) { return (int)((uint64_t)next() * n >> 32); }
};
// Deals 0..n-1 in a shuffled order, then reshuffles, so nothing repeats too soon.
static int deal(int32_t day, int n, uint32_t salt) {
  Rng q{(uint32_t)(day / n) * salt}; int o[64];
  for (int i = 0; i < n; i++) o[i] = i;
  for (int i = n - 1; i; i--) { int j = q.below(i + 1), t = o[i]; o[i] = o[j]; o[j] = t; }
  return o[day % n];
}
// Days before an update keep the antics they had. When you add more to the END of the list,
// add a line here: the first day (since 1970) that may use them, and the new total.
static const struct { int32_t from; int count; } EDITIONS[] = {{0, 33}, {20813, 60}};   // 20813 is Dec 26, 2026
static_assert(sizeof ANTICS / sizeof ANTICS[0] == 60, "Update EDITIONS too");
// The everyday antics are dealt like a deck of cards; rare ones have their own deck.
static int pickAntic(int32_t day, bool rare) {
  int list[64], n = 0, count = 0; for (auto &e : EDITIONS) if (day >= e.from) count = e.count;
  for (int i = 0; i < count; i++) if (ANTICS[i].rare == rare) list[n++] = i;
  if (rare) return list[Rng{(uint32_t)day * 15013u}.below(n)];
  int k = day % n, at = k < 2 ? deal(day - k, n, 104729) : -1;            // a new deck never starts with yesterday's card
  if (k < 2 && day > k && at == deal(day - k - 1, n, 104729)) k = 1 - k;
  return list[deal(day - day % n + k, n, 104729)];
}
Cat catFor(int32_t day, int force) {
  Rng r{(uint32_t)day * 7919u}; Cat c;
  c.coat = COATS[deal(day, 12, 7879)]; c.title = TITLES[r.below(12)]; c.first = NAMES[r.below(20)];
  bool rare = r.next() < 357913942u;                       // 1 day in 12
  c.antic = force >= 0 ? force : pickAntic(day, rare);
  c.say = ANTICS[c.antic].say[r.below(3)]; c.day = day;
  snprintf(c.name, sizeof c.name, "%s %s", c.title, c.first); return c;
}
static void dateLabel(int32_t day, char *out, int size) {  // days since 1970 -> "Dec 25"
  static const char *MON[] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
  int32_t z = day + 719468, era = z / 146097, doe = z - era * 146097, yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
  int32_t doy = doe - (365 * yoe + yoe / 4 - yoe / 100), mp = (5 * doy + 2) / 153;
  snprintf(out, size, "%s %d", MON[mp < 10 ? mp + 2 : mp - 10], (int)(doy - (153 * mp + 2) / 5 + 1));
}

/* ---------- Screens ---------- */
struct Heart { float x, y, t; };
static Heart hearts[21]; static int nh;
static float pets[7]; static int npet;

static void caption(const Cat &c, const char *say) {
  rect(0, 188, 320, 52, CREAM); rect(0, 188, 320, 3, INK);
  int cut = 0, len = strlen(say);                          // wrap onto two lines if needed
  if (textWidth(say, F13) > 256) for (int i = 0; i < len; i++) if (say[i] == ' ' && textWidth(say, F13, i) <= 256) cut = i;
  text(c.name, 10, cut ? 205 : 210, F16, rgb(0xc22550));
  if (ANTICS[c.antic].rare) { float q = textWidth(c.name, F16); put(rgb(0xffc13b), B(18 + q, cut ? 193 : 198, 38, 14, 7)); text("RARE", 37 + q, cut ? 204 : 209, F10, INK, CENTER); }
  text(say, 10, cut ? 219 : 228, F13, INK, LEFT, cut ? cut : -1); if (cut) text(say + cut + 1, 10, 233, F13, INK);
  blob(rgb(0x167a80), B(276, 196, 36, 36, 8)); put(WHITE, B(284, 204, 8, 8, 2), B(296, 204, 8, 8, 2), B(284, 216, 8, 8, 2), B(296, 216, 8, 8, 2));
}
static void boxScreen(const Toy &z, float t) {
  rect(0, 0, 320, 240, rgb(0xf7a8b8));
  for (int i = 0; i < 9; i++) { float C = cosf(i * .7f), S = sinf(i * .7f); put(rgb(0xf9bac7), L(26, 160, 150, 160 + C * 150, 150 + S * 150, 160 + C * 300, 150 + S * 300)); }
  if (z.today) { char d[24]; dateLabel(z.today, d, 12); strcat(d, ", today"); text(d, 160, 26, F17, INK, CENTER); }
  float o = z.opened ? z.clock - z.opened : 0, u = fmodf(t, 4), wig = !z.opened && u < 1.6f ? sinf(u * TAU * 1.25f) * .05f : 0, pk = o ? 0 : fmaxf(0, sinf(t * 1.1f)) * 17;
  put(0x22000000, E(160, 206, 86, 8));
  at(160, 204, 1, 1, wig, [&] {
    const Coat &c = z.cat.coat; blob(rgb(0x8f5a2c), B(-64, -88, 128, 20));
    if (z.opened) { O w; w.eyes = WIDE; head(0, -70 - ease(clampf((o - .2f) / .9f)) * 34, 1.3, c, w); }
    else blob(limb(c), T(-24, -80, -20, -76 - pk * 1.5f, -4, -80), T(24, -80, 20, -76 - pk * 1.5f, 4, -80));
    float a = z.opened ? mix(.12f, 1, ease(clampf(o / .7f))) : .12f;
    for (int k = -1; k < 2; k += 2) blob(rgb(0xe8bd7c), T(k * 64, -86, 0, -86, k * mix(4, 84, a), mix(-90, -112, a), k * mix(66, 112, a), mix(-90, -88, a)));
    blob(rgb(0xd39a57), B(-66, -84, 132, 84, 3)); put(rgb(0xe8bd7c), B(-10, -84, 20, 84));
    blob(CREAM, B(-48, -54, 96, 30, 3)); text("LIVE CAT", 0, -34, F17, rgb(0xc22550), CENTER);
  });
  if (!z.opened) text("Tap to open", 160, 231, F15, INK, CENTER);
}

static int cellX(int i) { return 8 + i % 3 * 103; }
static int cellY(int i) { return 38 + i / 3 * 99; }
static const int LAST_PAGE = 512 / 6 - 1;
static void catalog(const Toy &z) {
  const Color DEEP = rgb(0x0e5a60), FAINT = rgb(0x5fa9ad);
  rect(0, 0, 320, 240, rgb(0x167a80)); text("Cat-alog", 12, 26, F22, WHITE);
  bool older = z.page < LAST_PAGE, newer = z.page > 0;
  put(older ? DEEP : rgb(0x2b888d), B(190, 4, 34, 28, 7)); put(newer ? DEEP : rgb(0x2b888d), B(232, 4, 34, 28, 7)); put(DEEP, B(278, 4, 34, 28, 7));
  put(older ? WHITE : FAINT, L(3, 210, 12, 207, 15, 204, 18), L(3, 204, 18, 207, 21, 210, 24));
  put(newer ? WHITE : FAINT, L(3, 246, 12, 249, 15, 252, 18), L(3, 252, 18, 249, 21, 246, 24));
  put(WHITE, L(3, 290, 13, 295, 18, 300, 23), L(3, 300, 13, 295, 18, 290, 23));
  for (int i = 0; i < 6; i++) {
    int32_t d = z.today - z.page * 6 - i; int x = cellX(i), y = cellY(i); char s[12]; dateLabel(d, s, sizeof s);
    if (z.has(d)) {
      Cat c = catFor(d); put(rgb(ANTICS[c.antic].rare ? 0xffe08a : 0xfff5df), B(x, y, 98, 94, 8)); head(x + 49, y + 42, .95, c.coat);
      text(c.name, x + 49, y + 76, strlen(c.name) > 14 ? F10 : F12, INK, CENTER); text(s, x + 49, y + 89, F11, rgb(0x8a5564), CENTER);
    } else { put(DEEP, B(x, y, 98, 94, 8)); text("?", x + 49, y + 60, F40, FAINT, CENTER); text(s, x + 49, y + 86, F11, rgb(0xa9d6d8), CENTER); }
  }
}

/* ---------- Behaviour ---------- */
bool Toy::has(int32_t d) const { return d <= today && d > today - 512 && found[(d & 511) >> 3] >> (d & 7) & 1; }
static void show(Toy &z, int32_t d, Mode m) { z.day = d; z.cat = catFor(d); z.mode = m; z.clock = 1; z.t0 = 1; z.opened = 0; z.bite = -9; z.page = 0; nh = npet = 0; }
void Toy::start(int32_t date) { today = date; show(*this, date, has(date) ? M_CAT : M_BOX); }
void Toy::setToday(int32_t date) {
  if (date == today) return;
  int32_t gap = date - today;                             // forget days that left the 512 day window, or were ahead of a corrected clock
  if (gap >= 512 || gap <= -512) memset(found, 0, sizeof found);
  else if (gap > 0) for (int32_t d = today + 1; d <= date; d++) found[(d & 511) >> 3] &= ~(1 << (d & 7));
  else for (int32_t d = date + 1; d <= today; d++) found[(d & 511) >> 3] &= ~(1 << (d & 7));
  changed = true; start(date);
}
static void reveal(Toy &z) { z.found[(z.day & 511) >> 3] |= 1 << (z.day & 7); z.changed = true; show(z, z.day, M_CAT); }
void Toy::tick(float dt) {
  clock += dt;
  if (mode == M_BOX && opened && clock - opened > OPENING) reveal(*this);
  else if (clock > 3600 && mode != M_LOG && clock - bite > 5 && !nh && !opened) { clock = t0 = 1; npet = 0; }   // keep float time precise
}
void Toy::tap(float x, float y) {
  if (x < 0 || y < 0 || x >= ART_W || y >= ART_H) return;
  if (mode == M_BOX) { if (!opened) opened = clock; return; }
  if (mode == M_LOG) {
    if (y < 36) {
      if (x >= 272) show(*this, today, has(today) ? M_CAT : M_BOX);
      else if (x >= 228) { if (page) page--; }
      else if (x >= 186) { if (page < LAST_PAGE) page++; }
    } else for (int i = 0; i < 6; i++) { int32_t d = today - page * 6 - i; if (x >= cellX(i) && x < cellX(i) + 98 && y >= cellY(i) && y < cellY(i) + 94 && has(d)) { show(*this, d, M_CAT); break; } }
    return;
  }
  if (y > 188) { if (x > 262 && today) { mode = M_LOG; page = 0; nh = npet = 0; } return; }   // no calendar without a date
  if (clock - bite <= 1.3f) return;
  int k = 0; for (int i = 0; i < npet; i++) if (clock - pets[i] < 4) pets[k++] = pets[i];
  npet = k; pets[npet++] = clock;
  if (npet > 6) { bite = clock; npet = nh = 0; }
  else for (int i = 0; i < 3 && nh < 21; i++) hearts[nh++] = {x + (i - 1) * 14, y - i % 2 * 8, clock};
}
void Toy::draw(const char *note) {
  now = clock; purr = false; float t = clock - t0;
  if (mode == M_LOG) { now = 1; return catalog(*this); }
  if (mode == M_BOX) boxScreen(*this, t);
  else {
    bool b = clock - bite < 1.3f;
    if (b) { rect(0, 0, 320, 188, RED); O o; o.eyes = WIDE; o.mouth = BITE; o.flat = true; head(160, 128, 3.4f + sinf(clock * 11) * .12f, cat.coat, o); text("CHOMP!", 160, 28, F27, WHITE, CENTER); }
    else { purr = npet && clock - pets[npet - 1] < 1.1f; const Antic &a = ANTICS[cat.antic]; a.f(fmodf(t, a.len), cat.coat); purr = false; }
    int k = 0;
    for (int i = 0; i < nh; i++) if (clock - hearts[i].t < 1.2f) {
      Heart h = hearts[k++] = hearts[i]; float a = clock - h.t, x = h.x + sinf(a * 7 + h.x) * 5, y = h.y - a * 48;
      put(RED, E(x - 3.6f, y, 4.6), E(x + 3.6f, y, 4.6), T(x - 7.7f, y + 2, x + 7.7f, y + 2, x, y + 11));
    }
    nh = k; caption(cat, b ? "That was one pet too many." : cat.say);
  }
  if (note && *note) { float y = mode == M_BOX ? 36 : 0; rect(0, y, textWidth(note, F13) + 10, 17, INK); text(note, 5, y + 13, F13, WHITE); }   // below the date
}

}  // namespace esphome::cat_of_the_day
