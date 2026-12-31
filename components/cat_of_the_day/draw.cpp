// Drawing for speed: ESPHome builds for size. (clang has no such pragma and does not need it.)
#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC optimize("O2")
#endif
#include "draw.h"
#include <string.h>

namespace esphome::cat_of_the_day {

static const Color INK_ = rgb(0x2b1a24);
static const float PI_ = 3.14159265f;
struct P16 { int16_t x, y; };                              // 1/16 px
struct Cmd {
  enum : uint8_t { FILL, RECT, GLYPH } kind;
  uint8_t alpha;                                           // 0..32
  uint16_t color, first, count;
  int16_t clip;                                            // index of a clip Cmd, or -1
  int16_t x0, y0, x1, y1;                                  // pixel bounds, inclusive
  const Font *font;
};
static const int MAX_CMDS = 440, MAX_PTS = 6000, MAX_SHAPES = 320, MAX_W = int(ART_W * MAX_SCALE);
struct List { Cmd cmds[MAX_CMDS]; P16 pts[MAX_PTS]; uint32_t keys[MAX_CMDS]; int n; bool over; };
struct Work { List lists[2]; ShapeData shapes[MAX_SHAPES]; };   // this frame and the one before
struct Row { int16_t part[MAX_W + 2], step[MAX_W + 2]; };
static Work *work;
static Row *row_;
static List *cur;
static int nc, np, ns, clipAt, W, H;
static float K;                                            // pixels per art unit
static bool over;

struct M { float a, b, c, d, e, f; };
static M ms[8]; static int mt;

static inline uint16_t to565(Color c) { return ((c >> 8) & 0xF800) | ((c >> 5) & 0x07E0) | ((c >> 3) & 0x1F); }
size_t workBytes() { return sizeof(Work); }
size_t rowBytes() { return sizeof(Row); }
void useWork(void *memory, void *row) {
  work = static_cast<Work *>(memory); row_ = static_cast<Row *>(row); nc = np = ns = 0;
  if (work) memset(work, 0, sizeof(Work));
  cur = work ? &work->lists[0] : nullptr;
  if (row_) memset(row_, 0, sizeof(Row));
}
void beginFrame(int width, int height, float scale) {
  if (cur) { cur->n = nc; cur->over = over; cur = cur == &work->lists[0] ? &work->lists[1] : &work->lists[0]; }
  W = width > MAX_W ? MAX_W : width; H = height; K = scale; nc = np = ns = 0; clipAt = -1; over = false; mt = 0; ms[0] = {K, 0, 0, K, 0, 0};
}
DrawStats drawStats() { return {nc, np, ns, over}; }
ShapeData *newShape(ShapeData::Kind kind, int n, float w) {
  if (ns >= MAX_SHAPES) { over = true; ns = 0; }
  ShapeData *s = &work->shapes[ns++]; s->kind = kind; s->n = n; s->w = w; return s;
}

void pushAt(float x, float y, float sx, float sy, float r) {
  if (mt >= 7) { over = true; return; }
  const M &m = ms[mt]; float C = cosf(r), S = sinf(r);
  float a = C * sx, b = S * sx, c = -S * sy, d = C * sy;
  ms[++mt] = {m.a * a + m.c * b, m.b * a + m.d * b, m.a * c + m.c * d, m.b * c + m.d * d,
              m.a * x + m.c * y + m.e, m.b * x + m.d * y + m.f};
}
void popAt() { if (mt) mt--; }

/* ---- turning shapes into outlines ---- */
static inline void pt(float x, float y) {
  if (np >= MAX_PTS) { over = true; return; }
  const M &m = ms[mt];
  float X = (m.a * x + m.c * y + m.e) * 16, Y = (m.b * x + m.d * y + m.f) * 16;
  X = X < -20000 ? -20000 : X > 20000 ? 20000 : X; Y = Y < -20000 ? -20000 : Y > 20000 ? 20000 : Y;   // so crossings() fits 32 bits
  cur->pts[np++] = {(int16_t)lrintf(X), (int16_t)lrintf(Y)};
}
static float zoom() { const M &m = ms[mt]; return sqrtf(fabsf(m.a * m.d - m.b * m.c)); }
static int segs(float r) { int n = (int)ceilf(5.7f * sqrtf(r * zoom())); return n < 6 ? 6 : n > 52 ? 52 : n; }

// Arc from angle a, sweeping by s, including both ends
static void arc(float x, float y, float r, float a, float s) {
  int n = (int)ceilf(segs(r) * fabsf(s) / (2 * PI_)); if (n < 1) n = 1;
  float C = cosf(s / n), S = sinf(s / n), dx = r * cosf(a), dy = r * sinf(a);
  for (int i = 0; i <= n; i++) { pt(x + dx, y + dy); float t = dx * C - dy * S; dy = dx * S + dy * C; dx = t; }
}
static void ellipse(float x, float y, float rx, float ry, float rot, float dir = 1) {
  int n = segs(rx > ry ? rx : ry); float C = cosf(2 * PI_ / n), S = dir * sinf(2 * PI_ / n), u = 1, v = 0;
  float cr = rot ? cosf(rot) : 1, sr = rot ? sinf(rot) : 0;
  for (int i = 0; i < n; i++) { float a = u * rx, b = v * ry; pt(x + a * cr - b * sr, y + a * sr + b * cr); float t = u * C - v * S; v = u * S + v * C; u = t; }
}
static void poly(const float *v, int n, float g) {
  if (g <= 0) { for (int i = 0; i < n; i++) pt(v[i * 2], v[i * 2 + 1]); return; }
  float area = 0;
  for (int i = 0; i < n; i++) { int j = (i + 1) % n; area += v[i * 2] * v[j * 2 + 1] - v[j * 2] * v[i * 2 + 1]; }
  float o = area >= 0 ? 1 : -1;
  for (int i = 0; i < n; i++) {
    int p = (i + n - 1) % n, q = (i + 1) % n;
    float ax = v[i * 2] - v[p * 2], ay = v[i * 2 + 1] - v[p * 2 + 1], bx = v[q * 2] - v[i * 2], by = v[q * 2 + 1] - v[i * 2 + 1];
    float a0 = atan2f(-ax * o, ay * o), a1 = atan2f(-bx * o, by * o), s = a1 - a0;
    while (s > PI_) s -= 2 * PI_;
    while (s < -PI_) s += 2 * PI_;
    if (s * o > 0) arc(v[i * 2], v[i * 2 + 1], g, a0, s);
    else { pt(v[i * 2] + g * cosf(a0), v[i * 2 + 1] + g * sinf(a0)); pt(v[i * 2] + g * cosf(a1), v[i * 2 + 1] + g * sinf(a1)); }
  }
}
static void line(const ShapeData &s, float g) {
  const float *v = s.v; float h = s.w / 2 + g;
  float len = hypotf(v[2] - v[0], v[3] - v[1]) + hypotf(v[4] - v[2], v[5] - v[3]);
  bool straight = fabsf((v[2] - v[0]) * (v[5] - v[1]) - (v[3] - v[1]) * (v[4] - v[0])) < 0.05f;
  int n = straight ? 1 : (int)(2 + sqrtf(len * zoom()) * 0.8f); if (n > 10) n = 10;
  float X[11], Y[11], A[11];
  for (int i = 0; i <= n; i++) {
    float t = (float)i / n, u = 1 - t;
    X[i] = u * u * v[0] + 2 * u * t * v[2] + t * t * v[4]; Y[i] = u * u * v[1] + 2 * u * t * v[3] + t * t * v[5];
    float dx = u * (v[2] - v[0]) + t * (v[4] - v[2]), dy = u * (v[3] - v[1]) + t * (v[5] - v[3]);
    if (straight || fabsf(dx) + fabsf(dy) < 1e-4f) { dx = v[4] - v[0]; dy = v[5] - v[1]; }
    A[i] = atan2f(dy, dx);
  }
  for (int i = 0; i < n; i++) pt(X[i] + h * sinf(A[i]), Y[i] - h * cosf(A[i]));
  arc(X[n], Y[n], h, A[n] - PI_ / 2, PI_);
  for (int i = n - 1; i > 0; i--) pt(X[i] - h * sinf(A[i]), Y[i] + h * cosf(A[i]));
  arc(X[0], Y[0], h, A[0] + PI_ / 2, PI_);
}
static void outline(const ShapeData &s, float g) {
  const float *v = s.v;
  switch (s.kind) {
    case ShapeData::ELLIPSE: ellipse(v[0], v[1], v[2] + g, v[3] + g, v[4]); break;
    case ShapeData::POLY: poly(v, s.n, g); break;
    case ShapeData::LINE: line(s, g); break;
    case ShapeData::RRECT: {
      float r = v[4], x = v[0], y = v[1], w = v[2], h = v[3], R = r + g;
      if (r > w / 2) r = w / 2;
      if (r > h / 2) r = h / 2;
      R = r + g;
      if (R <= 0) { pt(x, y); pt(x + w, y); pt(x + w, y + h); pt(x, y + h); break; }
      arc(x + w - r, y + r, R, -PI_ / 2, PI_ / 2); arc(x + w - r, y + h - r, R, 0, PI_ / 2);
      arc(x + r, y + h - r, R, PI_ / 2, PI_ / 2); arc(x + r, y + r, R, PI_, PI_ / 2);
    }
  }
}
// Finish a shape whose points start at `first`. Returns its index, or -1 if it is off screen.
static int commit(int first, Color c, bool keep = false) {
  int n = np - first; if (n < 3) { np = first; return -1; }
  int x0 = 32767, y0 = 32767, x1 = -32768, y1 = -32768;
  for (int i = first; i < np; i++) { P16 p = cur->pts[i]; if (p.x < x0) x0 = p.x; if (p.x > x1) x1 = p.x; if (p.y < y0) y0 = p.y; if (p.y > y1) y1 = p.y; }
  x0 >>= 4; x1 >>= 4; y0 >>= 4; y1 >>= 4;
  if (!keep && (x1 < 0 || y1 < 0 || x0 >= W || y0 >= H)) { np = first; return -1; }
  if (nc >= MAX_CMDS) { over = true; np = first; return -1; }
  Cmd &k = cur->cmds[nc]; k.kind = Cmd::FILL; k.alpha = keep ? 0 : ((c >> 24) + 4) >> 3; k.color = to565(c);
  k.first = first; k.count = n; k.clip = clipAt; k.font = nullptr;
  k.x0 = x0 < 0 ? 0 : x0; k.x1 = x1 >= W ? W - 1 : x1; k.y0 = y0 < 0 ? 0 : y0; k.y1 = y1 >= H ? H - 1 : y1;
  return nc++;
}
void putN(Color c, const Shape *s, int n, float g) { for (int i = 0; i < n; i++) { int f = np; outline(*s[i], g); commit(f, c); } }
void blobN(Color c, const Shape *s, int n) { putN(INK_, s, n, 1.7f); putN(c, s, n, 0); }
void ring(Color c, float x, float y, float r, float w) {
  int f = np; ellipse(x, y, r + w / 2, r + w / 2, 0); pt(x + r + w / 2, y);
  pt(x + r - w / 2, y); ellipse(x, y, r - w / 2, r - w / 2, 0, -1); pt(x + r - w / 2, y); commit(f, c);
}
void rect(float ax, float ay, float aw, float ah, Color c) {
  if (nc >= MAX_CMDS) { over = true; return; }
  int x = lrintf(ax * K), y = lrintf(ay * K), x1 = lrintf((ax + aw) * K) - 1, y1 = lrintf((ay + ah) * K) - 1; if (x < 0) x = 0; if (y < 0) y = 0; if (x1 >= W) x1 = W - 1; if (y1 >= H) y1 = H - 1;
  if (x1 < x || y1 < y) return;
  cur->cmds[nc++] = {Cmd::RECT, 32, to565(c), 0, 0, -1, (int16_t)x, (int16_t)y, (int16_t)x1, (int16_t)y1, nullptr};
}
static int clipSave;
void beginClip(Shape s) { clipSave = clipAt; clipAt = -1; int f = np; outline(*s, 0); int k = commit(f, 0, true); clipAt = k; }
void endClip() { clipAt = clipSave; }

/* ---- text ---- */
static int ch(char c) { int k = (uint8_t)c - 32; return k < 0 || k > 94 ? '?' - 32 : k; }
float textWidth(const char *s, const Font &f, int len) { int w = 0; for (int i = 0; s[i] && i != len; i++) w += f.g[ch(s[i])].adv; return w / 16.f; }
void text(const char *s, float x, float y, const Font &f, Color c, Align a, int len) {
  if (a == CENTER) x -= textWidth(s, f, len) / 2;
  const M &m = ms[mt];
  for (int i = 0; s[i] && i != len; i++) {
    const Glyph &g = f.g[ch(s[i])];
    int X = (int)lrintf(m.a * x + m.c * y + m.e + g.x * K), Y = (int)lrintf(m.b * x + m.d * y + m.f + g.y * K);
    int w = (int)lrintf(g.w * K), h = (int)lrintf(g.h * K);
    if (w && h && X < W && Y < H && X + w > 0 && Y + h > 0) {
      if (nc >= MAX_CMDS) { over = true; return; }
      cur->cmds[nc++] = {Cmd::GLYPH, 32, to565(c), (uint16_t)ch(s[i]), 0, -1, (int16_t)X, (int16_t)Y, (int16_t)(X + w - 1), (int16_t)(Y + h - 1), &f};
    }
    x += g.adv / 16.f;
  }
}

/* ---- painting ---- */
static inline uint16_t blend(uint16_t d, uint16_t s, uint32_t a) {      // a: 0..32
  uint32_t D = (d | (uint32_t)d << 16) & 0x07E0F81F, S = (s | (uint32_t)s << 16) & 0x07E0F81F;
  D = (D + (((S - D) * a) >> 5)) & 0x07E0F81F; return D | D >> 16;
}
// The sides of a shape that reach into some rows: a strip asks each side once, not once per line of pixels.
struct Side { P16 a, b; };
static const int MAX_SIDES = 48;
struct Sides { int n; const Cmd *all; Side s[MAX_SIDES]; };
static void sides(const Cmd &k, int y0, int y1, Sides &out) {
  const int top = y0 * 16 + 2, low = y1 * 16 + 14; const P16 *p = cur->pts + k.first; P16 a = p[k.count - 1]; out.n = 0; out.all = nullptr;
  for (int i = 0; i < k.count; i++) {
    const P16 b = p[i];
    if ((a.y <= low || b.y <= low) && (a.y > top || b.y > top)) {
      if (out.n == MAX_SIDES) { out.all = &k; return; }    // never seen; then every side is asked
      out.s[out.n++] = {a, b};
    }
    a = b;
  }
}
static int crossings(const Sides &k, int Y, int *xs, int8_t *ws) {
  int n = 0;
  const auto side = [&](const P16 &a, const P16 &b) {
    bool u = a.y <= Y, v = b.y <= Y;
    if (u != v && n < 32) {
      int x = a.x + (Y - a.y) * (b.x - a.x) / (b.y - a.y), j = n++; int8_t w = u ? 1 : -1;
      while (j && xs[j - 1] > x) { xs[j] = xs[j - 1]; ws[j] = ws[j - 1]; j--; }
      xs[j] = x; ws[j] = w;
    }
  };
  if (k.all) { const P16 *p = cur->pts + k.all->first, *b = p + k.all->count - 1; for (int i = 0; i < k.all->count; i++) { side(*b, p[i]); b = p + i; } }
  else for (int i = 0; i < k.n; i++) side(k.s[i].a, k.s[i].b);
  return n;
}
static void fill(const Cmd &k, int y0, int y1, int x0, int x1, uint16_t *out) {
  int16_t *const part = row_->part, *const step = row_->step;
  int xs[32], cx[32]; int8_t ws[32], cw[32]; static Sides mine, clip;
  int a = k.y0 > y0 ? k.y0 : y0, b = k.y1 < y1 ? k.y1 : y1;
  sides(k, a, b, mine); if (k.clip >= 0) sides(cur->cmds[k.clip], a, b, clip);
  for (int y = a; y <= b; y++) {
    int lo = W, hi = -1, in0 = -1, in1 = W, lines = 0;     // in0..in1: covered whole by all four lines
    for (int s = 0; s < 4; s++) {
      int Y = y * 16 + 2 + s * 4, c0 = x0 * 16, c1 = (x1 + 1) * 16;
      if (k.clip >= 0) { int m = crossings(clip, Y, cx, cw); if (m < 2) continue; if (cx[0] > c0) c0 = cx[0]; if (cx[m - 1] < c1) c1 = cx[m - 1]; }
      int n = crossings(mine, Y, xs, ws), w = 0; if (n == 2) lines++;
      for (int i = 0; i + 1 < n; i++) {
        w += ws[i]; if (!w) continue;
        int xa = xs[i] < c0 ? c0 : xs[i], xb = xs[i + 1] > c1 ? c1 : xs[i + 1]; if (xb <= xa) { lines = -9; continue; }
        int ia = xa >> 4, ib = xb >> 4;
        if (ia < lo) { lo = ia; }
        if (ib > hi) { hi = ib; }
        if (ia > in0) { in0 = ia; }
        if (ib < in1) { in1 = ib; }
        if (ia == ib) part[ia] += xb - xa;
        else { part[ia] += 16 - (xa & 15); part[ib] += xb & 15; step[ia + 1] += 16; step[ib] -= 16; }
      }
    }
    if (hi < 0) continue;
    uint16_t *row = out + (y - y0) * W; int run = 0, al = k.alpha;
    in0 += 2; in1 -= 1;                                    // past the last step in, before the first step out
    const bool solid = lines == 4 && in1 > in0;
    for (int x = lo; x <= hi; x++) {
      if (solid && x == in0) {
        if (al >= 32) for (; x <= in1; x++) row[x] = k.color;
        else for (; x <= in1; x++) row[x] = blend(row[x], k.color, al);
      }
      run += step[x]; int cov = run + part[x]; step[x] = part[x] = 0;
      if (x > x1 || !cov) continue;
      int q = (cov * al + 32) >> 6;
      row[x] = q >= 32 ? k.color : blend(row[x], k.color, q);
    }
    step[hi + 1] = 0;
  }
}
// How much ink (0..15) of a glyph's pixel; none outside it.
static inline int ink(const Glyph &g, const uint8_t *bits, int x, int y) {
  if (x < 0 || y < 0 || x >= g.w || y >= g.h) return 0;
  int o = y * g.w + x; return o & 1 ? bits[o >> 1] & 15 : bits[o >> 1] >> 4;
}
static void glyph(const Cmd &k, int y0, int y1, int x0, int x1, uint16_t *out) {
  const Glyph &g = k.font->g[k.first]; const uint8_t *bits = k.font->bits + g.off;
  const int w = k.x1 - k.x0 + 1, h = k.y1 - k.y0 + 1, dx = g.w * 256 / w, dy = g.h * 256 / h;
  for (int y = k.y0 < y0 ? y0 : k.y0; y <= k.y1 && y <= y1; y++) {
    const int v = (y - k.y0) * dy + dy / 2 - 128, gy = v >> 8, fy = v & 255; uint16_t *r = out + (y - y0) * W;
    for (int x = k.x0 < x0 ? x0 : k.x0; x <= k.x1 && x <= x1; x++) {
      const int u = (x - k.x0) * dx + dx / 2 - 128, gx = u >> 8, fx = u & 255;
      const int top = ink(g, bits, gx, gy) * (256 - fx) + ink(g, bits, gx + 1, gy) * fx, low = ink(g, bits, gx, gy + 1) * (256 - fx) + ink(g, bits, gx + 1, gy + 1) * fx;
      const int a = (top * (256 - fy) + low * fy) * 2 / 15 >> 12;          // 0..32
      if (a) r[x] = a >= 32 ? k.color : blend(r[x], k.color, a);
    }
  }
}
void paintRows(int y0, int rows, int x0, int x1, uint16_t *out) {
  if (!work || !row_) return;
  const int y1 = (y0 + rows > H ? H : y0 + rows) - 1;
  for (int i = 0; i < nc; i++) {
    const Cmd &k = cur->cmds[i]; if (!k.alpha || k.y1 < y0 || k.y0 > y1 || k.x1 < x0 || k.x0 > x1) continue;
    if (k.kind == Cmd::FILL) fill(k, y0, y1, x0, x1, out);
    else if (k.kind == Cmd::GLYPH) glyph(k, y0, y1, x0, x1, out);
    else {
      const int xa = k.x0 < x0 ? x0 : k.x0, xb = k.x1 > x1 ? x1 : k.x1;
      for (int y = k.y0 < y0 ? y0 : k.y0; y <= k.y1 && y <= y1; y++) { uint16_t *r = out + (y - y0) * W; for (int x = xa; x <= xb; x++) r[x] = k.color; }
    }
  }
}

/* ---- what moved ---- */
static uint32_t mixed(uint32_t h, uint32_t v) { h = (h ^ v) * 0x9E3779B1u; return h ^ h >> 15; }
static uint32_t keyOf(const Cmd &k) {
  uint32_t h = mixed(mixed(k.kind | k.alpha << 8 | k.color << 16, (uint16_t)k.x0 | (uint32_t)(uint16_t)k.y0 << 16), (uint16_t)k.x1 | (uint32_t)(uint16_t)k.y1 << 16);
  if (k.clip >= 0) h = mixed(h, cur->keys[k.clip]);
  if (k.kind == Cmd::GLYPH) h = mixed(mixed(h, k.first), (uint32_t)(uintptr_t)k.font);
  if (k.kind == Cmd::FILL) for (int i = 0; i < k.count; i++) { P16 p = cur->pts[k.first + i]; h = mixed(h, (uint16_t)p.x | (uint32_t)(uint16_t)p.y << 16); }
  return h;
}
// Walks both lists of shapes side by side. What stands in both, in the same order, looks the same; the box of every other
// shape, where it was and where it is, is where the picture can differ.
void changes(Span *strips, int rows) {
  const int count = (H + rows - 1) / rows; for (int i = 0; i < count; i++) strips[i] = Span();
  if (!cur) return;
  const List &old = cur == &work->lists[0] ? work->lists[1] : work->lists[0];
  for (int i = 0; i < nc; i++) cur->keys[i] = keyOf(cur->cmds[i]);
  if (over || old.over) { for (int i = 0; i < count; i++) strips[i].add(0, W - 1); return; }
  const auto mark = [&](const Cmd &k) {
    if (!k.alpha) return;
    const int x0 = k.x0 < 0 ? 0 : k.x0, x1 = k.x1 >= W ? W - 1 : k.x1, y0 = k.y0 < 0 ? 0 : k.y0, y1 = k.y1 >= H ? H - 1 : k.y1;
    if (x1 >= x0) for (int s = y0 / rows; s <= y1 / rows && s < count && y1 >= y0; s++) strips[s].add(x0, x1);
  };
  int i = 0, j = 0;
  while (i < old.n || j < nc) {
    if (i < old.n && j < nc && old.keys[i] == cur->keys[j]) { i++; j++; continue; }
    int a = 1, b = 1; bool met = false;                    // where do they meet again?
    for (int d = 1; d <= 16 && !met; d++) for (int e = 0; e <= d && !met; e++)
      if (i + e < old.n && j + d - e < nc && old.keys[i + e] == cur->keys[j + d - e]) { a = e; b = d - e; met = true; }
    for (; a && i < old.n; a--) mark(old.cmds[i++]);
    for (; b && j < nc; b--) mark(cur->cmds[j++]);
  }
}

}  // namespace esphome::cat_of_the_day
