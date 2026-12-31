// More situations. Included by toy.cpp, which has the cat-drawing helpers.
// Each one is a function of time t (seconds, looping) and the cat's coat c.
// To add your own: write a function here, then list it in ANTICS in toy.cpp.
#pragma once
#ifdef CAT_OF_THE_DAY_TOY                                   // ESPHome includes every header in its main file; this one is only for toy.cpp

static const Color BROWN = rgb(0xa5613a), GOLD = rgb(0xffc13b), TEAL = rgb(0x167a80), BLUE = rgb(0x4fb3d9), GREEN = rgb(0x4f9e3f), LEAF = rgb(0x6fbf4b), GREY = rgb(0xc9d0d8);
static void bubble(const char *s, float x, float y) {      // x, y: tip of the tail, bubble sits up and right
  float w = textWidth(s, F13B) + 22, l = x + 4 + w > 314 ? 314 - w : x + 4;
  blob(WHITE, B(l, y - 38, w, 24, 10)); put(WHITE, T(x + 14, y - 18, x + 30, y - 18, x + 6, y - 4)); text(s, l + w / 2, y - 21, F13B, INK, CENTER);
}
static void star(float x, float y, float r, Color c) { put(c, T(x, y - r, x + r * .3f, y - r * .3f, x + r, y, x + r * .3f, y + r * .3f, x, y + r, x - r * .3f, y + r * .3f, x - r, y, x - r * .3f, y - r * .3f)); }
static void note(float x, float y, Color c) { put(c, E(x, y, 5, 4, -.3), L(2.4, x + 4, y - 1, x + 4, y - 9, x + 4, y - 17), L(3, x + 4, y - 17, x + 8, y - 15, x + 11, y - 11)); }
static void fish(float x, float y, float s, float dir, float rot, Color c) { at(x, y, s * dir, s, rot, [&] { blob(c, T(-10, 0, -22, -9, -22, 9), E(0, 0, 14, 8)); put(INK, E(7, -2, 1.8)); }); }
static void shades(float x, float y, float s) { at(x, y, s, s, 0, [&] { put(INK, B(-22, -8, 21, 16, 5), B(1, -8, 21, 16, 5), B(-24, -8, 48, 4, 1)); put(0x99ffffff, L(2, -17, -4, -15, -3, -13, 0), L(2, 6, -4, 8, -3, 10, 0)); }); }
static void loaf(float x, float y, float s, const Coat &c, const O &o = O()) {
  at(x, y, s * o.sq, s / o.sq, o.rot, [&] {
    Shape body = B(-37, -34, 74, 34, 17); Color b = rgb(c.b);
    blob(limb(c), L(9, 30, -8, 52, -2, 44, -18 + sinf(now * 2.4f) * 4)); blob(rgb(c.a), body);
    inside(body, [&] {
      if (c.p == Coat::TABBY) for (int k = -1; k < 2; k += 2) put(b, L(4, k * 38, -26, k * 30, -24, k * 25, -28), L(4, k * 38, -15, k * 30, -13, k * 25, -16));
      if (c.p == Coat::TUX) put(b, E(0, -10, 16, 16));
      if (c.p == Coat::PATCH) { put(b, E(28, -24, 13, 11)); put(rgb(c.d), E(-28, -14, 11, 10)); }
    });
    head(0, -42, 1, c, o);
  });
}
static O look(Eyes e, float lx = 0, float ly = 0, Mouth m = CALM) { O o; o.eyes = e; o.lx = lx; o.ly = ly; o.mouth = m; return o; }
static void paw(const Coat &c, float x0, float y0, float x1, float y1) { blob(limb(c), L(11, x0, y0, (x0 + x1) / 2, (y0 + y1) / 2 - 6, x1, y1)); blob(toe(c), E(x1, y1, 8, 7)); }

/* ---------- Everyday ---------- */
static void laptop(float t, const Coat &c) {
  room(0xd8e6c8, 0x8a5a3c); window(248, 16, 0x9bdcf2); blob(rgb(0xb56b45), B(-6, 144, 332, 60));
  blob(rgb(0x3d3947), B(34, 26, 156, 104, 7)); put(WHITE, B(41, 33, 142, 90, 3)); text("Dear boss,", 48, 49, F13, INK);
  static const char *K[] = {"ggggggggggg", "hjkl;;;;;;;;;", "7777777777", "zzzzzzzzzzz"}; int n = (int)(t * 9);
  for (int i = 0; i < 4 && n > 0; i++) { int l = strlen(K[i]); text(K[i], 48, 66 + i * 16, F13, INK, LEFT, n < l ? n : l); n -= l; }
  blob(GREY, B(22, 134, 190, 13, 4));
  O o = look(t < 5.6f ? HALF : HAPPY, -1, .4); loaf(166 + sinf(t * 5) * 1.5f, 140, .95, c, o);
  if (t > 5.6f) { blob(RED, B(56, 88, 56, 24, 8)); text("SENT!", 84, 105, F13B, WHITE, CENTER); }
}
static void tissue(float t, const Coat &c) {
  room(0xf5d6e4, 0x9a7fb0); frame(138, 26);
  auto cube = [&](float x, float y, float r) { at(x, y, 1, 1, r, [] { put(WHITE, T(-10, -20, -14, -38, -3, -31, 6, -40, 10, -20)); blob(BLUE, B(-29, -24, 58, 46, 5)); put(WHITE, E(-15, -8, 5), E(3, 6, 5), E(17, -10, 5)); }); };
  O o; o.run = t * 5.5f;
  if (t < 2.4f) { float x = mix(-50, 256, seg(t, 0, 2.4)); shadow(x, 180, 40); side(x, 180, 1, 1, c, o); cube(x + 34, 134 + sinf(t * 5) * 2, 0); }
  else if (t < 5.4f) {
    float k = seg(t, 3.1, 5.4), x = mix(248, 64, k); if (t < 3.1f) o.still = true;
    shadow(x, 180, 40); float d = t < 3.1f ? 1 : -1; side(x, 180, 1, d, c, o); cube(x + 34 * d, 134 + (o.still ? 0 : sinf(t * 5) * 2), t < 3.1f ? -.15 : 0);
    if (t < 3.1f) text("BONK!", 210, 84, F22, RED, CENTER);
  } else { shadow(74, 180, 32); sit(74, 180, 1.05, c); cube(74, 118, sinf(t * 2) * .06f); if (t < 6.1f) text("BONK!", 110, 70, F22, RED, CENTER); else bubble("Who turned off the sun?", 104, 118); }
}
static void tail(float t, const Coat &c) {
  room(0xffe3a8, 0xc07a4a); window(24, 18, 0x9bdcf2); blob(rgb(0xe8745a), E(160, 177, 88, 9));
  if (t < 4.6f) {
    float a = t * t * .5f; O o; o.run = t * 5.5f; o.eyes = WIDE; float d = cosf(a); if (fabsf(d) < .18f) d = d < 0 ? -.18 : .18;
    for (int i = 0; i < 3; i++) put(0x99ffffff, L(3, 160 - 74, 150 - i * 24, 160, 168 - i * 24, 160 + 74, 150 - i * 24));
    side(160, 180, 1.15, d, c, o);
  } else {
    O o = look(DIZZY); o.tilt = sinf(t * 4) * .25f; o.rot = sinf(t * 4) * .06f; sit(160, 180, 1.15, c, o);
    for (int i = 0; i < 4; i++) { float a = t * 3 + i * 1.57f; star(160 + cosf(a) * 46, 70 + sinf(a) * 9, 8, i % 2 ? RED : GOLD); }
    if (t > 6) bubble("I caught it?", 200, 112);
  }
}
static void bowl(float t, const Coat &c) {
  room(0xcfe8dc, 0x8a5a3c); frame(30, 22); blob(rgb(0xb56b45), B(-6, 150, 332, 14, 4)); put(rgb(0x8a4f35), B(24, 166, 12, 30), B(284, 166, 12, 30));
  bool wet = t > 5.2f; O o = look(t > 6.4f ? HALF : wet ? SHUT : WIDE, 1, .1); o.flat = wet; sit(100, 151, 1, c, o);
  float a = t * 1.3f, fx = 226 + sinf(a) * 22, d = cosf(a) > 0 ? 1 : -1; bool aim = t > 4.4f && t < 5.8f; if (aim) { fx = 206; d = -1; }
  blob(rgb(0xdff4fa), E(226, 104, 50, 46)); inside(E(226, 104, 48, 44), [] { put(rgb(0x7fcfec), B(170, 84, 112, 80)); put(rgb(0xe0b878), E(226, 152, 46, 12)); put(GREEN, L(4, 248, 146, 256, 126, 246, 108), L(4, 254, 146, 262, 132, 258, 118)); });
  fish(fx, 108 + sinf(t * 2) * 5, .95, d, aim ? .4 : 0, rgb(0xf7a23b)); put(0xccffffff, L(4, 188, 92, 192, 76, 204, 68));
  if (t > 4.9f && t < 5.7f) put(rgb(0x7fcfec), L(6, 198, 98, 160, 34, 116, mix(60, 88, seg(t, 4.9, 5.2))));
  if (wet) for (int i = 0; i < 5; i++) { float k = fmodf(t * .9f + i * .23f, 1); put(rgb(0x7fcfec), E(74 + i * 13, 100 + k * 46, 2.5, 4)); }
}
static void paper(float t, const Coat &c) {
  room(0xd6eef5, 0xa9c4cc); blob(GREY, B(228, 36, 64, 8, 3)); float k = seg(t, .5, 6), r = mix(25, 9, k);
  put(WHITE, B(252 - r, 66, 14, 118)); shadow(150, 182, 34);
  O o = look(t > 6.6f ? HAPPY : WIDE, 1, -.5); sit(156, 180, 1.05, c, o);
  blob(WHITE, E(252, 66, r)); at(252, 66, 1, 1, t < 6 ? t * -9 : 0, [&] { put(rgb(0xb98a5e), E(0, 0, 7)); put(GREY, L(2, 9, 0, 10, 0, r - 2, 0)); });
  if (t < 6.2f) { float a = sinf(t * 5); paw(c, 172, 122, 222 + a * 5, 78 + a * 14); }
  int n = (int)(k * 24);
  for (int i = 0; i < n; i++) { float x = 70 + (i * 53) % 190, y = 180 - i / 8 * 15; blob(WHITE, E(x, y, 22, 11)); put(GREY, L(2, x - 10, y, x, y - 7, x + 9, y + 1)); }
}
static void laser(float t, const Coat &c) {
  room(0x4a5a8c, 0x6a4f7a); window(130, 18, 0x1b2150);
  auto pos = [](float u) { return 160 + sinf(u * 2.6f) * 118; };
  if (t < 4.8f) {
    float x = pos(t), y = pos(t - .28f), d = x > y ? 1 : -1; O o; o.run = t * 5.5f; o.eyes = WIDE; o.ly = 1; shadow(y, 182, 38); side(y, 181, 1, d, c, o); put(0x66ff3030, E(x, 174, 9)); put(rgb(0xff2020), E(x, 174, 4.5));
  } else {
    O o = look(WIDE, 0, -1); o.cross = true; bool bap = t > 6.9f && t < 7.5f; if (bap || t > 7.5f) o = look(bap ? SHUT : DIZZY); shadow(160, 181, 34); sit(160, 181, 1.15, c, o);
    if (t < 7.2f) { put(0x66ff3030, E(160, 94, 9)); put(rgb(0xff2020), E(160, 94, 4.5)); }
    if (bap) { paw(c, 184, 140, 164, 96); text("BAP!", 226, 90, F22, RED, CENTER); }
  }
}
static void tree(float t, const Coat &c) {
  room(0xf3d9c0, 0x9c5f45); window(18, 18, 0x31407a); for (int i = 0; i < 8; i++) put(WHITE, E(27 + (i * 23) % 46, 28 + fmodf(i * 13 + t * 9, 44), 1.6));
  float f = seg(t, 5, 5.7), a = f > 0 ? f * f * 1.42f : sinf(t * 5) * .02f * (1 + t); const int BX[] = {-26, 18, -38, 4, 40, -12, 26}, BY[] = {-94, -78, -48, -40, -46, -128, -112};
  at(134, 176 - f * 34, 1, 1, a, [&] {
    blob(rgb(0x7a4a2c), B(-8, -30, 16, 26)); blob(RED, T(-22, -20, 22, -20, 16, 2, -16, 2));
    blob(rgb(0x2f7d4a), T(-62, -28, 62, -28, 0, -100)); blob(rgb(0x378c54), T(-50, -68, 50, -68, 0, -134)); blob(rgb(0x419a5f), T(-36, -106, 36, -106, 0, -160));
    for (int i = 0; i < 7; i++) put(i % 3 == 0 ? RED : i % 3 == 1 ? GOLD : BLUE, E(BX[i], BY[i], 5)); star(0, -160, 13, GOLD);
    if (t > 1) { float s = ease(seg(t, 1, 1.3)); O o = look(f == 1 ? HALF : WIDE, sinf(t * 2), f > 0 ? 1 : 0, f > 0 && f < 1 ? OH : CALM); head(0, -82, .9f * s, c, o); if (s == 1) blob(toe(c), E(-20, -62, 8, 6), E(20, -62, 8, 6)); }
  });
  if (t > 5 && t < 6.4f) text("TIMBER!", 66, 116, F22, RED, CENTER);
}
static void vacuum(float t, const Coat &c) {
  room(0xd9d3f0, 0xb98a63); frame(236, 24); window(30, 16, 0x9bdcf2); float a = t * TAU / 8, x = 160 + sinf(a) * 100, d = cosf(a);
  for (int i = 0; i < 6; i++) { float q = 40 + i * 48; if (fabsf(q - x) > 44) put(rgb(0x8a6547), E(q, 182, 3, 2), E(q + 7, 179, 2, 1.5)); }
  shadow(x, 184, 44); blob(rgb(0x3d3947), B(x - 42, 168, 84, 15, 7)); put(fmodf(t, 1) < .5f ? rgb(0x8fff6a) : TEAL, E(x + (d > 0 ? 30 : -30), 175, 3));
  O o; o.rot = d * .05f; sit(x, 169, 1.05, c, o); shades(x, 105, 1.05);
  for (int i = 0; i < 3; i++) put(0x99ffffff, L(2.5, x - (d > 0 ? 54 : -54), 150 - i * 16, x - d * 66, 150 - i * 16, x - d * 82, 150 - i * 16));
}
static void pizza(float t, const Coat &c) {
  room(0xffd0b0, 0xc98d5e); frame(28, 20); int k = (int)(t / 1.8f); float u = fmodf(t, 1.8f); bool done = k >= 4; if (done) k = 4;
  float reach = done ? 0 : fminf(seg(u, .3, .6), 1 - seg(u, .7, 1.1)); bool got = !done && u > .62f; float sx = 206 + (3 - k) * 0 + k * 26;
  O o = look(done ? OPEN : u > 1.1f ? HAPPY : OPEN, done ? -1 : 1, done ? -1 : .6); head(120, 92, 1.05, c, o);
  auto slice = [](float x, float y) { blob(rgb(0xffd65a), T(x - 13, y - 9, x + 13, y - 9, x, y + 10)); put(rgb(0xc9823f), B(x - 15, y - 12, 30, 6, 3)); put(RED, E(x - 3, y - 1, 3), E(x + 5, y - 3, 2.4)); };
  blob(rgb(0xb56b45), B(-6, 116, 332, 14, 4)); put(rgb(0x8a4f35), B(0, 131, 320, 57)); blob(WHITE, B(186, 111, 116, 7, 3));
  for (int i = k + got; i < 4; i++) slice(206 + i * 26, 98);
  blob(toe(c), E(98, 117, 9, 7));
  if (reach > 0 || got) { float px = mix(142, sx - 4, reach), py = mix(112, 100, reach); if (got && u < 1.3f) slice(px + 6, py - 4); paw(c, 138, 116, px, py); } else blob(toe(c), E(142, 117, 9, 7));
  if (done) { bubble("What pizza?", 152, 78); for (int i = 0; i < 5; i++) put(rgb(0xc9823f), E(200 + i * 19, 109 + i % 2, 2)); }
}
static void bird(float t, const Coat &c) {
  room(0xe4d3f2, 0x9a6a4a); blob(CREAM, B(166, 18, 126, 104, 4)); put(rgb(0x9bdcf2), B(173, 25, 112, 90)); put(LEAF, E(196, 118, 40, 14), E(262, 120, 42, 18)); put(WHITE, E(200, 42, 14, 6), E(212, 38, 12, 7)); blob(CREAM, B(158, 114, 142, 10, 3));
  bool rude = t > 5; float hop = fabsf(sinf(t * 4)) * (rude ? 0 : 9), bx = 226 + (rude ? 0 : sinf(t * 1.1f) * 26), by = 98 - hop, d = rude ? -1 : cosf(t * 1.1f) > 0 ? 1 : -1;
  put(INK, L(2, bx - 4, by + 10, bx - 4, by + 13, bx - 4, 113 - hop), L(2, bx + 4, by + 10, bx + 4, by + 13, bx + 4, 113 - hop));
  at(bx, by, d, 1, 0, [&] { blob(rgb(0xf0b428), T(12, -8, 24, -5, 12, -1)); if (rude) put(RED, L(5, 18, 0, 22, 4, 26, 3)); blob(RED, T(-12, 0, -28, -8, -24, 4), E(0, 0, 16, 13)); put(rgb(0xb82f52), E(-3, 2, 8, 5)); put(WHITE, E(7, -5, 3.6)); put(INK, E(8, -5, 1.8)); });
  bool ek = !rude && fmodf(t, 1.6f) < 1; O o = look(WIDE, 1, -.4, ek && sinf(t * 11) > 0 ? OH : CALM); if (rude) o.puff = t < 6.5f; shadow(92, 180, 32); sit(92, 180, 1.1, c, o);
  if (ek) text("ek ek ek ek", 92, 74, F15, INK, CENTER); if (rude && t < 7) text("PBBBT!", 226, 74, F17, RED, CENTER);
}
static void hungry(float t, const Coat &c) {
  room(0xffdf9e, 0x7fa8b8); window(14, 14, 0x9bdcf2); int k = (int)(t / 2.2f); float u = fmodf(t, 2.2f); bool yell = k < 3 && u > .5f && u < 1.8f;
  shadow(110, 180, 34); shadow(222, 182, 36); O o = look(yell ? SHUT : k < 3 ? OPEN : HALF, k < 3 ? 0 : 1, k < 3 ? 0 : .8, yell ? YELL : CALM); o.tilt = yell ? sinf(t * 11) * .05f : 0; sit(110, 180, 1.15, c, o);
  put(rgb(0x9b6530), E(222, 163, 26, 11)); for (int i = 0; i < 9; i++) put(rgb(0xb98a5e), E(202 + i * 5, 158 - (i % 3) * 3 + abs(i - 4), 4, 3)); blob(RED, T(190, 164, 254, 164, 246, 182, 198, 182)); text("CAT", 222, 179, F13B, WHITE, CENTER);
  if (yell) { static const char *M[] = {"meow", "MEEEOW", "MEEEEOOOW!"}; const Font *F[] = {&F17, &F22, &F27}; text(M[k], 222, 62 + sinf(t * 11), *F[k], RED, CENTER); }
  if (k >= 3) bubble("I can see the bottom.", 134, 118);
}
static void melt(float t, const Coat &c) {
  room(0xc9e4e8, 0xb07a52); frame(40, 14); const Color SOFA = rgb(0xd9607a), DK = rgb(0xb94560);
  blob(SOFA, B(60, 54, 200, 80, 18)); blob(DK, B(66, 104, 188, 40, 8)); blob(SOFA, B(42, 84, 34, 88, 14), B(244, 84, 34, 88, 14)); blob(rgb(0xc9506a), B(76, 140, 168, 30, 4));
  float k = ease(seg(t, 1, 5)), hy = mix(82, 150, k), p = ease(seg(t, 4.6, 6.4)); Color a = rgb(c.a);
  if (p > 0) blob(a, E(160, 180, mix(12, 64, p), 7));
  blob(limb(c), L(9, 190, 100, 222, 100, 214, 78 + sinf(t * 2) * 4)); blob(a, E(160, 104, mix(38, 30, k), mix(20, 12, k)), L(mix(40, 34, k), 160, 104, 158, 120, 160, hy + 12));
  if (c.p == Coat::TABBY) for (int i = 0; i < 4; i++) { float y = 102 + i * 11; if (y < hy - 14) put(rgb(c.b), L(4, 148, y, 160, y + 4, 172, y)); }
  if (c.p == Coat::PATCH) put(rgb(c.b), E(166, 104, 10, 7));
  O o = look(t > 5 ? SHUT : HALF, 0, .5); o.tilt = k * .25f; o.flat = k > .8f; head(160, hy, 1.05, c, o); if (p > 0) blob(toe(c), E(124, 180, 9, 5), E(200, 180, 9, 5));
  if (t > 6.5f) bubble("I live on the floor now.", 188, 146);
}
static void door(float t, const Coat &c) {
  room(0xf2e2b8, 0xa9744f); frame(40, 24); float d = ease(seg(t, 1.6, 2.1)) * (1 - ease(seg(t, 5, 5.4)));
  blob(CREAM, B(192, 22, 92, 140, 2)); put(rgb(0x9bdcf2), B(199, 29, 78, 86)); put(LEAF, B(199, 104, 78, 54)); put(GOLD, E(256, 50, 11)); put(GREEN, E(216, 100, 15, 17));
  float w = mix(78, 15, d); blob(TEAL, B(199, 29, w, 129, 2)); if (d < .4f) put(rgb(0x0e5a60), B(209, 40, w - 20, 42, 3), B(209, 94, w - 20, 52, 3)); put(GOLD, E(199 + w - 7, 96, d > .5f ? 2.5 : 4));
  bool open = t > 2.1f && t < 5; O o = look(open ? HALF : OPEN, open && t > 3.4f ? -1 : 1, 0, t < 1.4f || t > 5.7f ? (sinf(t * 5) > 0 ? OH : CALM) : CALM); shadow(110, 180, 32); sit(110, 180, 1.1, c, o);
  if (t < 1.5f) bubble("OPEN IT!", 100, 74); else if (t > 3.2f && t < 5) bubble("Hmm. No.", 100, 74); else if (t > 5.8f) bubble("OPEN IT!", 100, 74);
}
static void yarn(float t, const Coat &c) {
  room(0xd3ecd0, 0xb98a63); window(128, 16, 0x9bdcf2); float x = t < 2.2f ? mix(-60, 380, seg(t, 0, 2.2)) : t < 4.6f ? mix(380, -60, seg(t, 2.5, 4.6)) : mix(-60, 160, ease(seg(t, 4.8, 6)));
  put(rgb(0xe86fa0), L(3, t < 2.2f ? -10 : 330, 182, 160, 186, x, 182)); shadow(x, 182, 34);
  at(x, 148, 1, 1, t < 6 ? (x - 160) / 34 : sinf(t * 3) * .08f, [&] {
    blob(limb(c), L(9, 24, 18, 46, 24, 50, 6)); O o = look(t > 6 ? DIZZY : WIDE); head(0, -47, .95, c, o); blob(toe(c), E(-34, 4, 9, 7), E(34, 0, 9, 7));
    Shape b = E(0, 0, 33); blob(rgb(0xf08ab4), b); inside(b, [] { const Color K = rgb(0xc94f86); for (int i = -2; i < 3; i++) put(K, L(2.4, -34, i * 13, 0, i * 13 + 12, 34, i * 13)); for (int i = -1; i < 2; i++) put(K, L(2.4, i * 15 - 10, -34, i * 15 + 10, 0, i * 15 - 10, 34)); });
  });
  if (t > 6.5f) bubble("The yarn started it.", 196, 104);
}
static void selfie(float t, const Coat &c) {
  if (t < 4) {
    room(0xbfe0f0, 0xb07a52); window(66, 20, 0xffd6a0); float k = ease(seg(t, .4, 3.2)); O o = look(k > .8f ? WIDE : OPEN, 0, k * .6f); o.cross = k > .8f; head(mix(200, 164, k), mix(130, 88, k), mix(1, 4.2, k), c, o);
    for (int k2 = 0; k2 < 4; k2++) { float X = k2 & 1 ? 300 : 20, Y = k2 & 2 ? 174 : 14, a = k2 & 1 ? -20 : 20, b = k2 & 2 ? -20 : 20; put(WHITE, L(4, X, Y, X + a / 2, Y, X + a, Y), L(4, X, Y, X, Y + b / 2, X, Y + b)); }
    put(RED, E(38, 32, 5)); if (t > 3.7f) rect(0, 0, 320, 188, WHITE);
  } else {
    rect(0, 0, 320, 188, rgb(0x5b4a8a)); float k = ease(seg(t, 4, 4.4));
    at(160, mix(-90, 92, k), 1, 1, -.07, [&] { blob(WHITE, B(-78, -78, 156, 160, 4)); Shape p = B(-68, -68, 136, 112); put(rgb(0xbfe0f0), p); O o = look(WIDE); o.cross = true; o.tilt = .3; head(4, -10, 1.75, c, o); text("my best side", 0, 68, F17, INK, CENTER); });
  }
}
static void blanket(float t, const Coat &c) {
  room(0xe9d8c4, 0x9c6a4f); frame(232, 22); float x = 150 + sinf(t * .9f) * 58, d = cosf(t * .9f) > 0 ? 1 : -1, w = sinf(t * 5) * 2; shadow(x, 182, 58);
  blob(limb(c), L(9, x - d * 44, 172, x - d * 68, 172, x - d * 70, 150 + sinf(t * 5) * 6)); const Color Q = rgb(0x5a8fd0); float hx = x + d * 22;
  blob(Q, T(hx - 23, 128, hx - 19, 100 + w, hx - 5, 116), T(hx + 23, 128, hx + 19, 100 + w, hx + 5, 116), E(hx, 134 + w / 2, 28, 24), E(x, 156, 54, 27), B(x - 60, 160, 120, 21, 7));
  put(Q, E(hx, 134 + w / 2, 28, 24), E(x, 156, 54, 27)); for (int i = 0; i < 7; i++) put(rgb(0xbcd8f5), E(x - 42 + i * 14, 160 + (i % 2 ? 10 : -4), 4));
  if (t > 3.6f && t < 6.4f) { put(INK, B(hx - 21, 126, 42, 17, 8)); for (int k = -1; k < 2; k += 2) { put(rgb(c.e), E(hx + k * 9, 134, 5.5)); put(INK, E(hx + k * 9 + d * 1.5f, 134, 2, 4)); } }
  if (t < 3) bubble("Where did the cat go?", 62, 86); else if (t > 6.4f) bubble("Nobody here.", hx > 190 ? 90 : hx, 98);
}
static void sneeze(float t, const Coat &c) {
  room(0xd9ecc8, 0xb98a63); float z = seg(t, 3.3, 3.8), hit = t > 3.3f ? sinf((t - 3.3f) * 5) * expf(-(t - 3.3f)) * .5f : 0;
  at(70, 24, 1, 1, hit + (t > 3.3f ? .25f : 0), [] { frame(-22, 0); }); blob(rgb(0x8a4f35), B(26, 120, 60, 8, 3)); if (z < 1) at(56 - z * 70, 118 - sinf(z * 3) * 40, 1, 1, -z * 5, [] { blob(TEAL, B(-8, -26, 16, 26, 5)); blob(RED, E(0, -32, 8)); });
  float x = mix(150, 236, ease(z)); O o = look(OPEN); if (t > .6f) o = look(SHUT, 0, 0, OH); if (t > 2) { o.tilt = -.18; o.sq = .94; } if (t > 3.3f) { o = look(SHUT, 0, 0, YELL); o.rot = (1 - z) * .3f; } if (t > 4.3f) o = look(WIDE, sinf(t * 2)); shadow(x, 180, 32); sit(x, 180, 1.15, c, o);
  if (t > .6f && t < 1.6f) text("ah...", 214, 84, F17, INK, CENTER); else if (t > 1.8f && t < 3.2f) text("AAAH...", 226, 80, F22, INK, CENTER); else if (t > 3.3f && t < 4.6f) text("CHOOOO!", 170, 46, F27, RED, CENTER);
  if (t > 3.3f && t < 4.2f) for (int i = 0; i < 9; i++) { float k = seg(t, 3.3, 4.2); put(0x99ffffff, E(x - 34 - k * (60 + i * 17), 128 + (i - 4) * k * 13, 5 + k * 5)); }
  if (t > 5) bubble("Bless me.", 160, 82);
}
static void butterfly(float t, const Coat &c) {
  rect(0, 0, 320, 188, rgb(0xaee3f5)); put(GOLD, E(276, 34, 18)); put(WHITE, E(70, 40, 24, 10), E(88, 34, 18, 11)); put(LEAF, E(60, 190, 150, 44), E(270, 192, 140, 38)); put(rgb(0x5fae3f), B(0, 172, 320, 18));
  for (int i = 0; i < 6; i++) { float X = 24 + i * 55; put(GREEN, L(2.5, X, 178, X, 170, X + 2, 160)); put(i % 2 ? RED : WHITE, E(X - 3, 158, 4), E(X + 6, 158, 4), E(X + 2, 154, 4), E(X + 2, 162, 4)); put(GOLD, E(X + 2, 158, 3)); }
  float k = ease(seg(t, 2.6, 3.6)) * (1 - ease(seg(t, 6.6, 7.6))), bx = mix(160 + cosf(t * 1.9f) * 96, 160, k), by = mix(66 + sinf(t * 3.1f) * 26, 121, k), fl = fabsf(sinf(t * (k > .9f ? 4 : 17)));
  O o = look(k > .9f ? WIDE : OPEN, clampf((bx - 160) / 60, -1, 1), clampf((by - 104) / 40, -1, 1)); o.cross = k > .9f; sit(160, 180, 1.15, c, o);
  float w = 4 + fl * 11; at(bx, by, 1 - k * .45f, 1 - k * .45f, 0, [&] { bx = by = 0; blob(rgb(0xf58a3c), E(bx - w * .7f, by - 6, w, 9, .4), E(bx + w * .7f, by - 6, w, 9, -.4)); blob(GOLD, E(bx - w * .5f, by + 5, w * .7f, 6), E(bx + w * .5f, by + 5, w * .7f, 6)); put(INK, L(3.5, bx, by - 8, bx, by, bx, by + 9)); });
  if (k > .9f && t > 4.3f) bubble("Nobody move.", 192, 108);
}
static void piano(float t, const Coat &c) {
  room(0xb9a7e0, 0x6a4f7a); blob(rgb(0x3a2430), B(-8, 128, 336, 14, 3), B(-8, 142, 336, 60)); float x = mix(-70, 390, t / 8);
  for (int i = 0; i < 16; i++) { bool dn = fabsf(i * 20 + 10 - (x + sinf(t * 5) * 26)) < 11; put(WHITE, B(i * 20 + 1, 144 + (dn ? 4 : 0), 18, 40, 2)); }
  for (int i = 0; i < 16; i++) if (i % 7 != 2 && i % 7 != 6) put(INK, B(i * 20 + 14, 143, 12, 24, 2));
  O o; o.run = t * 5.5f; o.eyes = HAPPY; side(x, 131, 1, 1, c, o); static const Color N[] = {RED, GOLD, WHITE, rgb(0x8fff9a)};
  for (int i = 0; i < 12; i++) { float a = t - .5f - i * .6f; if (a > 0 && a < 2.2f) note(-40 + (.5f + i * .6f) * 57 + sinf(a * 4) * 6, 104 - a * 44, N[i % 4]); }
  if (t > .8f && t < 7) text((int)(t / .8f) % 2 ? "PLINK" : "PLONK", 160 + ((int)(t / .8f) % 3 - 1) * 90, 38, F17, WHITE, CENTER);
}
static void mirror(float t, const Coat &c) {
  room(0xf7cdb8, 0x9c6a4f); window(20, 16, 0x9bdcf2); blob(rgb(0xd9a03c), B(186, 26, 104, 148, 30)); put(rgb(0xcfe9f2), B(195, 35, 86, 130, 24));
  bool boo = t > 2.4f, odd = t > 5; O r = look(boo ? WIDE : OPEN, -1); r.puff = boo && !odd; if (odd) { r = look(HAPPY); } inside(E(238, 100, 43, 66), [&] { put(rgb(0xb9dbe8), B(190, 150, 100, 20)); }); at(238, 162, -.86, .86, 0, [&] { sit(0, 0, 1.02, c, r); });
  put(0x99ffffff, L(5, 206, 72, 214, 56, 226, 48)); O o = look(boo ? WIDE : OPEN, 1, 0, odd ? OH : CALM); o.puff = boo; float x = 100 - ease(seg(t, 5.6, 6)) * 46; shadow(x, 180, 32); sit(x, 180, 1.1, c, o);
  if (boo && t < 3.6f) text("!", 144, 84, F40, RED, CENTER); if (odd) text("?!", 152, 84, F27, RED, CENTER);
}
static void balloon(float t, const Coat &c) {
  rect(0, 0, 320, 188, rgb(0xb5e2f7)); put(WHITE, E(50, 60, 26, 10), E(68, 52, 18, 12), E(262, 90, 28, 10), E(250, 82, 16, 11)); put(LEAF, E(160, 196, 230, 28)); blob(RED, T(18, 158, 62, 158, 40, 136)); blob(CREAM, B(23, 158, 34, 20));
  float up = ease(seg(t, .5, 3.6)), f = seg(t, 6, 6.5), y = mix(180, 150, up) + f * f * 30, x = 160 + sinf(t * 1.4f) * 12 * up * (1 - f);
  if (f == 0) { const int BX[] = {-30, 0, 30}; const Color K[] = {RED, GOLD, BLUE}; for (int i = 0; i < 3; i++) put(INK, L(1.4, x, y - 30, x + BX[i] * .3f, y - 90, x + BX[i], 48 - (i == 1) * 12 + (1 - up) * 14)); for (int i = 0; i < 3; i++) { float bx = x + BX[i], by = 30 - (i == 1) * 8 + (1 - up) * 14; blob(K[i], E(bx, by, 17, 20)); put(0x99ffffff, E(bx - 5, by - 7, 4, 6)); } }
  O o = look(up > .1f && f < 1 ? WIDE : f == 1 ? HALF : HAPPY, 0, 1, up > .5f && f < 1 ? OH : CALM); if (f == 1) o.sq = 1 + .25f * (1 - seg(t, 6.5, 6.9)); shadow(x, 181, 34 - up * 16 * (1 - f)); sit(x, y, .95, c, o);
  if (t > 6 && t < 7) text("POP!", 160, 44, F27, RED, CENTER); if (t > 7) bubble("I was flying.", 188, 118);
}
static void bath(float t, const Coat &c) {
  room(0xc5e8ea, 0xe6eef0); for (int i = 0; i < 9; i++) put(rgb(0xa9d6da), B(i * 36, 0, 2, 153)); for (int i = 1; i < 5; i++) put(rgb(0xa9d6da), B(0, i * 34, 320, 2));
  blob(GREY, L(7, 262, 124, 262, 40, 226, 34)); blob(GREY, T(206, 40, 240, 40, 232, 30, 214, 30)); for (int i = 0; i < 9; i++) { float k = fmodf(t * 1.6f + i * .37f, 1); put(BLUE, L(2, 208 + i * 4, 46 + k * 66, 208 + i * 4, 49 + k * 66, 208 + i * 4, 53 + k * 66)); }
  O o = look(HALF, 0, t > 5.5f ? -.5 : 0, CALM); o.flat = true; o.tilt = sinf(t * 1.5f) * .04f; blob(rgb(c.a), E(150, 134, 27, 32)); head(150, 94, 1.15, c, o); blob(WHITE, E(138, 70, 11), E(162, 70, 11), E(150, 61, 13)); put(WHITE, E(150, 69, 14, 9));
  float dx = 92 + sinf(t * 1.2f) * 12; blob(GOLD, E(dx, 116, 15, 10), E(dx + 9, 102, 9)); put(rgb(0xf0782c), T(dx + 16, 100, dx + 26, 103, dx + 16, 106)); put(INK, E(dx + 11, 100, 1.6));
  for (int i = 0; i < 9; i++) blob(WHITE, E(74 + i * 20, 124 + sinf(t * 2 + i) * 2, 13, 10)); blob(WHITE, B(52, 126, 206, 46, 20)); blob(WHITE, B(44, 122, 222, 10, 5)); blob(GOLD, E(84, 178, 10, 7), E(226, 178, 10, 7)); blob(toe(c), E(124, 124, 9, 7), E(178, 124, 9, 7));
  for (int i = 0; i < 5; i++) { float k = fmodf(t * .3f + i * .2f, 1); ring(WHITE, 60 + i * 50 + sinf(t * 2 + i) * 6, 112 - k * 100, 4 + i % 3, 1.5); }
}
static void plant(float t, const Coat &c) {
  room(0xf6e3cf, 0xa9744f); window(24, 18, 0x9bdcf2); float pull = ease(seg(t, 1.4, 3)) * (t < 3.2f), sp = t > 3.2f ? sinf((t - 3.2f) * 5) * expf(-(t - 3.2f) * 1.7f) : 0, tx = 214 - pull * 62 - sp * 46, ty = 66 + pull * 44; bool ow = t > 3.35f;
  shadow(110, 180, 32); shadow(222, 182, 26); O o = look(ow ? DIZZY : t > 1.2f ? HAPPY : OPEN, 1, -.4); o.tilt = ow ? -.2f * expf(-(t - 3.3f)) : pull * -.12f; if (t > 5.4f) o = look(HALF, 1); sit(110, 180, 1.1, c, o);
  put(GREEN, L(5, 222, 150, 224, 100, tx, ty)); for (int i = 0; i < 5; i++) { float k = .2f + i * .2f, u = 1 - k, X = u * u * 222 + 2 * u * k * 224 + k * k * tx, Y = u * u * 150 + 2 * u * k * 100 + k * k * ty; blob(LEAF, E(X + (i % 2 ? 15 : -15), Y - 4, 16, 7, i % 2 ? -.5 : .5)); }
  blob(LEAF, E(tx - 8, ty, 15, 8, .3)); blob(rgb(0xd9734a), T(194, 144, 250, 144, 242, 182, 202, 182), B(190, 138, 64, 11, 3));
  if (ow) blob(LEAF, E(118, 88, 17, 7, .25)); if (t > 3.3f && t < 4.3f) text("THWAP!", 160, 46, F27, RED, CENTER); if (t > 5.6f) bubble("Rude salad.", 140, 104);
}

/* ---------- Rare ---------- */
static void toast(float t, const Coat &c) {
  room(0xffe9b0, 0xd98f6a); window(24, 16, 0x9bdcf2); blob(rgb(0xb56b45), B(-6, 156, 332, 40)); float k = seg(t, 2, 2.35), y = t < 2 ? 160 : k < 1 ? mix(160, 24, k * (2 - k)) : mix(24, 60, ease(seg(t, 2.35, 2.75)));
  if (t > 2) at(174, y, 1, 1, t > 2.75f ? sinf(t * 3) * .03f : 0, [&] {
    blob(rgb(0xb8743a), B(-41, -36, 82, 92, 20)); put(rgb(0xf5d59a), B(-34, -29, 68, 80, 15)); O o = look(t < 3.2f ? WIDE : HAPPY, 0, 0, t < 3 ? OH : CALM); head(0, 6, .9, c, o);
    if (t > 5) { float b = ease(seg(t, 5, 5.3)); blob(rgb(0xffe45c), B(-12, mix(-70, -26, b), 24, 13, 3)); }
  });
  float sh = t < 2 ? sinf(t * 11) * 1.2f : 0; blob(GREY, B(116 + sh, 92, 116, 72, 16)); put(WHITE, B(126 + sh, 100, 10, 44, 5)); put(INK, B(128 + sh, 91, 92, 5, 2)); blob(INK, B(232 + sh, t < 2 ? 136 : 106, 13, 9, 3)); put(RED, E(214 + sh, 148, 5));
  if (t > 2 && t < 3.3f) text("DING!", 268, 62, F27, RED, CENTER); if (t < 2) for (int i = 0; i < 3; i++) put(0x66ffffff, L(4, 146 + i * 28, 82, 138 + i * 28 + sinf(t * 6 + i) * 6, 66, 148 + i * 28, 48));
}
static void hero(float t, const Coat &c) {
  rect(0, 0, 320, 188, rgb(0xff9a6b)); put(rgb(0xffb67a), B(0, 0, 320, 60)); put(rgb(0xffe08a), E(250, 70, 30));
  for (int L_ = 0; L_ < 2; L_++) for (int i = 0; i < 8; i++) { float w = 52, x = fmodf(i * w - t * (L_ ? 64 : 26) + 832, 416) - 56; int h = 46 + (i * 37 + L_ * 20) % 52 - L_ * 16; put(rgb(L_ ? 0x4a3a6b : 0x8a5a8a), B(x, 188 - h, 46, h + 4)); if (L_) for (int q = 0; q < 4; q++) if ((i + q) % 3) put(rgb(0xffd65a), B(x + 8 + q % 2 * 18, 196 - h + q / 2 * 16, 9, 8)); }
  float y = 104 + sinf(t * 2.2f) * 12, f = sinf(t * 5) * 7; at(150, y, 1, 1, -.12, [&] {
    blob(RED, T(18, -44, -20, -52, -66, -60 + f, -96, -46 - f, -88, -26 + f, -50, -24 - f, 6, -24)); O o; o.run = 1.35; o.eyes = OPEN; o.lx = 1; side(0, 0, 1.15, 1, c, o); blob(limb(c), L(11, 34, -22, 60, -20, 80, -30)); blob(toe(c), E(82, -31, 9, 8)); });
  at(150, y, 1, 1, -.12, [&] { put(rgb(0x2a4fb0), B(20, -60, 40, 14, 6)); for (int k = -1; k < 2; k += 2) { put(WHITE, E(39 + k * 9.5f, -53, 5.5)); put(INK, E(40.5f + k * 9.5f, -53, 2.6)); } });
  for (int i = 0; i < 5; i++) { float k = fmodf(t * 1.3f + i * .31f, 1); put(0x99ffffff, L(2.5, 340 - k * 420, 20 + i * 27, 320 - k * 420, 20 + i * 27, 300 - k * 420, 20 + i * 27)); }
}
static void dj(float t, const Coat &c) {
  rect(0, 0, 320, 188, rgb(0x2a1a4a)); static const Color K[] = {0x66e8436a, 0x6640d0e0, 0x66ffc13b, 0x668fff6a}; for (int i = 0; i < 4; i++) { float a = sinf(t * 1.7f + i * 1.4f) * 70; put(K[i], T(40 + i * 80, -4, 20 + i * 80 + a, 188, 80 + i * 80 + a, 188)); }
  blob(GREY, E(160, 6, 17)); for (int i = 0; i < 5; i++) put(i % 2 ? WHITE : BLUE, B(147 + i * 6, 2 + i % 3 * 4, 4, 4)); float bob = fabsf(sinf(t * 6.3f)) * 6; O o = look(OPEN, 0, 0, sinf(t * 3) > .6f ? OH : CALM); o.tilt = sinf(t * 6.3f) * .1f; sit(160, 160 - bob, 1.2, c, o);
  float hy = 88 - bob; put(rgb(0x40d0e0), L(5, 128, hy - 4, 160, hy - 58, 192, hy - 4)); blob(rgb(0x40d0e0), B(121, hy - 12, 12, 24, 5), B(187, hy - 12, 12, 24, 5)); shades(160, hy, 1.15);
  blob(rgb(0x3d3947), B(34, 136, 252, 60, 8)); for (int k = -1; k < 2; k += 2) { float X = 160 + k * 74; blob(INK, E(X, 162, 36, 18)); put(rgb(0x5a5568), E(X, 162, 26, 13)); put(k < 0 ? RED : GOLD, E(X, 162, 11, 6)); put(WHITE, E(X + cosf(t * 5) * 20, 162 + sinf(t * 5) * 10, 2)); }
  for (int i = 0; i < 6; i++) { float h = 6 + fabsf(sinf(t * 5 + i * 1.9f)) * 24; put(i < 3 ? rgb(0x8fff6a) : GOLD, B(142 + i * 6.4f, 180 - h, 4, h)); } paw(c, 132, 122, 98 + sinf(t * 5) * 8, 152); paw(c, 188, 122, 226, 152);
  for (int i = 0; i < 4; i++) { float k = fmodf(t * .5f + i * .25f, 1); note(i % 2 ? 268 + i * 9 : 34 + i * 12, 128 - k * 110, i % 2 ? GOLD : WHITE); }
}
static void wizard(float t, const Coat &c) {
  rect(0, 0, 320, 188, rgb(0x33265e)); rect(0, 158, 320, 30, rgb(0x5a3f6a)); for (int i = 0; i < 22; i++) put(rgb(0x7a66b8), E((i * 73) % 320, (i * 41) % 150, 1.3)); put(rgb(0xffe98a), E(276, 36, 20)); put(rgb(0x33265e), E(285, 30, 18));
  bool zap = fmodf(t, 2) > 1.4f; int n = 1 + (int)(t / 2); shadow(130, 180, 34); O o = look(zap ? WIDE : HAPPY, 1, -.4); sit(130, 180, 1.15, c, o);
  blob(rgb(0x6a4fd0), T(96, 92, 164, 92, 136, 26 + sinf(t * 3) * 2)); blob(rgb(0x6a4fd0), E(130, 93, 45, 8)); star(130, 70, 10, GOLD); star(148, 84, 5, WHITE); star(116, 84, 5, WHITE);
  float wx = 196, wy = 108 + sinf(t * 3.14f) * 8; put(rgb(0x8a5a3c), L(4, 176, 134, 186, 122, wx, wy)); paw(c, 152, 140, 178, 132); star(wx, wy, zap ? 15 : 8, GOLD);
  for (int i = 0; i < n && i < 5; i++) { float a = t * 1.1f + i * 1.26f; fish(236 + cosf(a) * 54, 92 + sinf(a) * 44, .8, sinf(a) > 0 ? -1 : 1, 0, i % 2 ? RED : GOLD); }
  for (int i = 0; i < 7; i++) { float k = fmodf(t * .8f + i * .14f, 1), a = i * 2.4f; star(wx + cosf(a) * k * 46, wy + sinf(a) * k * 46, 5 * (1 - k), i % 2 ? WHITE : GOLD); }
  if (t > 8) bubble("Dinner is served.", 150, 84);
}
#endif
