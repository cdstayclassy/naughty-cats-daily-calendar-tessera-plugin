// The cat and the cup are the toy's own, unchanged: firmware/CatOfTheDay/toy.cpp. The box moves slower than there, for
// four pictures a second instead of 25, and its rays stand still, so only the box is drawn again. To add an antic, copy its function from there.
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
    blob(limb(c), L(8, -28, -32, -48, -34, -50, -58 + sinf(now * 9) * 5));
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

/* ---------- Today's cat ---------- */
static const char *CUP_SAYS[3] = {"The cup was looking at me funny.", "Gravity still works. You are welcome.", "It was my cup. Now it is my floor cup."};
static const float CUP_SECONDS = 9, OPENING = 1.6;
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
Cat catFor(int32_t day) {
  Rng r{(uint32_t)day * 7919u}; Cat c;
  c.coat = COATS[deal(day, 12, 7879)]; c.title = TITLES[r.below(12)]; c.first = NAMES[r.below(20)];
  r.next();                                                // the full toy decides here whether the antic is a rare one
  c.say = CUP_SAYS[r.below(3)];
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
  text(say, 10, cut ? 219 : 228, F13, INK, LEFT, cut ? cut : -1); if (cut) text(say + cut + 1, 10, 233, F13, INK);
  // A small box: puts the cat back, so the box can be tried again. The Cat-alog button's place on the full toy.
  blob(rgb(0xd39a57), B(278, 204, 32, 26, 2)); blob(rgb(0xe8bd7c), B(274, 199, 40, 8, 2)); put(rgb(0xe8bd7c), B(291, 208, 6, 21));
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

/* ---------- Behaviour ---------- */
static void show(Toy &z, bool boxed) { z.boxed = boxed; z.clock = z.t0 = 1; z.opened = 0; z.bite = -9; nh = npet = 0; }
void Toy::setToday(int32_t date) { if (date == today) return; today = date; cat = catFor(date); show(*this, true); }
void Toy::closeBox() { show(*this, true); }
void Toy::tick(float dt) {
  clock += dt;
  if (boxed && opened && clock - opened > OPENING) show(*this, false);
  else if (clock > 3600 && clock - bite > 5 && !nh && !opened) { clock = t0 = 1; npet = 0; }   // keep float time precise
}
void Toy::tap(float x, float y) {
  if (x < 0 || y < 0 || x >= ART_W || y >= ART_H) return;
  if (boxed) { if (!opened) opened = clock; return; }
  if (y > 188) { if (x > 262) closeBox(); return; }
  if (clock - bite <= 1.3f) return;
  int k = 0; for (int i = 0; i < npet; i++) if (clock - pets[i] < 4) pets[k++] = pets[i];
  npet = k; pets[npet++] = clock;
  if (npet > 6) { bite = clock; npet = nh = 0; }
  else for (int i = 0; i < 3 && nh < 21; i++) hearts[nh++] = {x + (i - 1) * 14, y - i % 2 * 8, clock};
}
void Toy::draw(const char *note) {
  now = clock; purr = false; float t = clock - t0;
  if (boxed) boxScreen(*this, t);
  else {
    bool b = clock - bite < 1.3f;
    if (b) { rect(0, 0, 320, 188, RED); O o; o.eyes = WIDE; o.mouth = BITE; o.flat = true; head(160, 128, 3.4f + sinf(clock * 30) * .12f, cat.coat, o); text("CHOMP!", 160, 28, F27, WHITE, CENTER); }
    else { purr = npet && clock - pets[npet - 1] < 1.1f; cup(fmodf(t, CUP_SECONDS), cat.coat); purr = false; }
    int k = 0;
    for (int i = 0; i < nh; i++) if (clock - hearts[i].t < 1.2f) {
      Heart h = hearts[k++] = hearts[i]; float a = clock - h.t, x = h.x + sinf(a * 7 + h.x) * 5, y = h.y - a * 48;
      put(RED, E(x - 3.6f, y, 4.6), E(x + 3.6f, y, 4.6), T(x - 7.7f, y + 2, x + 7.7f, y + 2, x, y + 11));
    }
    nh = k; caption(cat, b ? "That was one pet too many." : cat.say);
  }
  if (note && *note) { float y = boxed ? 36 : 0; rect(0, y, textWidth(note, F13) + 10, 17, INK); text(note, 5, y + 13, F13, WHITE); }   // below the date
}

}  // namespace esphome::cat_of_the_day
