// Even more situations. Included by toy.cpp after more_antics.h, and uses its helpers too.
#pragma once
#ifdef CAT_OF_THE_DAY_TOY                                   // ESPHome includes every header in its main file; this one is only for toy.cpp

static const Color DARK = rgb(0x3d3947), WOOD = rgb(0xb56b45), WOOD2 = rgb(0x8a4f35), SKIN = rgb(0xf0b890);
static void mouse(float x, float y, float s, float dir) {
  at(x, y, s * dir, s, 0, [] {
    blob(PINK, L(2.5, -14, -5, -26, -2, -30, -12)); blob(GREY, E(-8, -22, 7), E(6, -24, 7), E(0, -11, 15, 11)); put(PINK, E(-8, -22, 4), E(6, -24, 4), E(15, -11, 2.6));
    put(INK, E(7, -14, 1.8)); put(INK, L(1, 12, -9, 18, -7, 22, -7), L(1, 12, -11, 18, -12, 22, -13)); blob(PINK, E(-6, -1, 4, 2.5), E(6, -1, 4, 2.5));
  });
}
static void mustache(float x, float y, float s, Color c = INK) { at(x, y, s, s, 0, [&] { put(c, E(-6, 0, 7, 4, .25), E(6, 0, 7, 4, -.25), L(3, -12, 0, -17, 0, -18, -6), L(3, 12, 0, 17, 0, 18, -6)); }); }
static void crown(float x, float y, float s) { at(x, y, s, s, 0, [] { blob(GOLD, T(-18, 0, -22, -20, -10, -10, 0, -26, 10, -10, 22, -20, 18, 0)); put(RED, E(0, -6, 3)); put(BLUE, E(-10, -5, 2.4), E(10, -5, 2.4)); }); }

/* ---------- Everyday ---------- */
static void meeting(float t, const Coat &c) {
  rect(0, 0, 320, 188, rgb(0x2b2f3f)); static const uint32_t W[] = {0xffe3a8, 0xcfe8dc, 0xe4d3f2, 0xcfe0ff}; bool on = t > 3.5f;
  for (int i = 0; i < 4; i++) { float x = i & 1 ? 163 : 7, y = i & 2 ? 96 : 6; if (i == (on ? 2 : 0)) put(GOLD, B(x - 3, y - 3, 156, 92, 8)); blob(rgb(W[i]), B(x, y, 150, 86, 6)); }
  bool yap = !on && sinf(t * 5) > 0; O o = look(on ? HALF : OPEN, 0, 0, yap ? OH : CALM); head(82, 60, .95, c, o); put(RED, E(20, 80, 8)); put(WHITE, L(2.4, 16, 76, 20, 80, 24, 84), L(2.4, 24, 76, 20, 80, 16, 84));
  O z = look(SHUT); z.tilt = .25 + sinf(t * 2) * .05f; head(238, 62, .9, COATS[(c.a >> 8) % 12], z); text(fmodf(t, 2) < 1 ? "z" : "z Z", 274, 34, F17, INK, CENTER);
  const Coat &r = COATS[7]; blob(rgb(r.a), L(9, 82, 150, 74, 128, 88 + sinf(t * 4) * 8, 108), E(82, 158, 30, 21)); put(rgb(r.b), E(100, 164, 9, 7)); blob(rgb(r.a), E(66, 177, 10, 4), E(98, 177, 10, 4));
  O u = look(WIDE, sinf(t * 2)); at(238, 134, 1, -1, 0, [&] { head(0, 0, .9, COATS[1], u); });
  if (!on) text("mlem mlem", 116, 24, F13B, INK, CENTER); if (t > 1.2f) { blob(WHITE, B(172, 155, 132, 22, 10)); text(on ? "Turn around, Kevin." : "You are on mute.", 238, 171, F13B, INK, CENTER); }
}
static void fridge(float t, const Coat &c) {
  bool lit = t > 4.2f; room(lit ? 0xffe9c4 : 0x2f3560, lit ? 0xb98a63 : 0x403a5c); blob(lit ? WHITE : rgb(0xb8c0d8), B(178, 14, 92, 158, 8)); put(rgb(0xfff3b0), B(186, 22, 76, 142, 4)); if (!lit) put(0x44fff3b0, T(186, 24, 186, 164, 20, 188, 20, 90));
  blob(lit ? WHITE : rgb(0xb8c0d8), B(270, 14, 34, 158, 5)); for (int i = 0; i < 3; i++) put(GREY, B(186, 62 + i * 36, 76, 4)); blob(GOLD, T(196, 61, 226, 61, 196, 42)); blob(RED, B(236, 38, 14, 23, 3)); blob(rgb(0x8fd06a), E(206, 88, 11, 9)); blob(WHITE, B(230, 72, 18, 25, 3)); fish(222, 124, .9, 1, 0, BLUE);
  O o = look(lit ? WIDE : sinf(t * 1.6f) > 0 ? OPEN : HALF, lit ? 0 : sinf(t * 1.6f)); if (lit) o.puff = t < 5.6f; float x = lit ? 112 : 112 + sinf(t * 5) * 1.5f; shadow(x, 180, 32); sit(x, 180, 1.15, c, o); fish(x + 4, 125, 1, 1, sinf(t * 3) * .06f, rgb(0xf7a23b));
  if (lit && t < 5.4f) text("CLICK!", 60, 44, F22, RED, CENTER); else if (lit) bubble("What fish?", 18, 58); else if (t > 1) text("munch munch", 74, 56, F13B, WHITE, CENTER);
}
static void cone(float t, const Coat &c) {
  room(0xd3ecd0, 0xb07a52); frame(30, 22); shadow(150, 180, 34); O o = look(t > 5.5f ? HAPPY : HALF, t > 5.5f ? 0 : sinf(t)); o.tilt = sinf(t * 1.3f) * .08f; sit(150, 180, 1.1, c, o);
  at(150, 114, 1, 1, o.tilt, [&] { blob(rgb(0xeaf6ff), T(-54, -44, 54, -44, 22, 26, -22, 26), E(0, -44, 54, 13)); put(rgb(0xcfe4f2), E(0, -44, 48, 9)); O i = o; i.tilt = 0; head(0, -14, 1, c, i); put(0x66ffffff, T(-46, -38, -30, -38, -14, 20, -20, 20)); blob(RED, B(-23, 20, 46, 8, 4)); });
  for (int k = 0; k < 3; k++) if (t > 1 && fmodf(t * 1.6f, 4) > k) { float r = 14 + k * 12; put(RED, L(3.5, 232 + r * .5f, 74 - r, 232 + r * 1.3f, 74, 232 + r * .5f, 74 + r)); }
  if (t > 1 && t < 3.6f) text("bzzt... fish news...", 238, 28, F13B, INK, CENTER); else if (t > 3.8f && t < 5.5f) text("...tuna, 9 cents...", 238, 28, F13B, INK, CENTER); else if (t > 5.6f) bubble("Great signal!", 196, 58);
}
static void hairball(float t, const Coat &c) {
  room(0xf0d8e8, 0xa9744f); window(24, 18, 0x9bdcf2); float u = fmodf(t, 1.2f); bool hk = t < 3.6f && u > .4f, go = t > 3.9f; float f = seg(t, 4, 4.7);
  blob(TEAL, T(222, 166, 246, 166, 250, 172, 282, 176, 284, 184, 222, 184)); blob(WHITE, B(220, 181, 66, 5, 2)); put(WHITE, L(2, 250, 172, 254, 168, 258, 172), L(2, 260, 174, 264, 170, 268, 174));
  O o = look(hk ? SHUT : OPEN, 0, 0, hk ? OH : CALM); if (hk) { o.sq = 1.08f + sinf(t * 11) * .06f; o.tilt = .1; } if (go) { o = look(t < 5 ? SHUT : HAPPY, 1, .5, t < 4.9f ? YELL : CALM); } shadow(108, 180, 34); sit(108, 180, 1.15, c, o);
  if (go) at(mix(124, 240, f), mix(126, 160, f) - sinf(f * 3.14f) * 46, 1, 1, f * 9, [&] { for (int i = 0; i < 9; i++) put(INK, L(2, cosf(i * .7f) * 8, sinf(i * .7f) * 8, cosf(i * .7f) * 13, sinf(i * .7f) * 13, cosf(i * .7f + .4f) * 15, sinf(i * .7f + .4f) * 15)); blob(rgb(c.b == 0xffffff ? c.a : c.b), E(0, 0, 12, 10)); });
  if (hk) { static const char *H[] = {"hck", "HCK", "HCCKK!"}; int n = (int)(t / 1.2f); text(H[n], 204, 88, n ? F22 : F17, INK, CENTER); }
  if (go && t < 5.2f) text("BLORP!", 214, 74, F27, RED, CENTER); if (t > 5.8f) bubble("A gift, for your shoe.", 142, 104);
}
static void toot(float t, const Coat &c) {
  room(0xcfe8f5, 0x9a6a4a); window(32, 18, 0x9bdcf2); frame(236, 24); bool p = t > 2; float x = 140;
  if (t < 3) { O o = look(t < 1.6f ? HAPPY : p ? WIDE : OPEN, p ? 1 : 0, p ? .6 : 0, p && t > 2.3f ? OH : CALM); o.puff = t > 2.3f; shadow(x, 180, 32); sit(x, 180, 1.15, c, o); }
  else if (t < 3.7f) { O o; o.run = t * 5.5f; o.eyes = WIDE; side(mix(130, -100, seg(t, 3, 3.7)), 180, 1.1, -1, c, o); }
  if (p) { float k = seg(t, 2, 5.4), a = t - 2; for (int i = 0; i < 6; i++) { float q = i * 1.05f; put(0x997fbf4a, E(196 + cosf(q + a * .4f) * 22 * k, 160 - k * 34 + sinf(q) * 14 * k, 7 + 15 * k)); } if (t < 3.2f) text("pffft!", 236, 124, F22, rgb(0x4f8a2f), CENTER); if (t > 3.6f) put(INK, E(188, 122, 2.5), E(204, 122, 2.5), L(2, 190, 134, 196, 129, 202, 134)); }
  if (t > 4.6f) { float q = ease(seg(t, 4.6, 5)); O o = look(OPEN, 1); o.tilt = .2; head(mix(-30, 20, q), 132, 1.1, c, o); if (t > 5.4f) bubble("It was the dog.", 46, 114); }
}
static void litter(float t, const Coat &c) {
  room(0xd8e4f5, 0x8fa3b8); blob(WHITE, B(232, 40, 60, 18, 4)); text("TOILET", 262, 54, F13B, INK, CENTER); bool read = t > 3.2f; float w = read ? 0 : sinf(t * 11) * 2;
  if (!read) for (int i = 0; i < 16; i++) { float k = fmodf(t * 1.5f + i * .137f, 1), d = i % 2 ? 1 : -1; put(rgb(0xd9c08a), E(150 + d * (30 + k * (50 + i * 5)), 142 - sinf(k * 3.1f) * (50 + i * 3) + k * 30, 3)); }
  O o = look(read ? (t > 6 ? WIDE : HALF) : SHUT, 0, read && t < 6 ? .8 : 0); sit(150 + w, 172, 1.15, c, o);
  if (read) { float y = mix(200, 112, ease(seg(t, 3.2, 3.7))) + (t > 6 ? 8 : 0); float h = fminf(58, 180 - y); if (h > 4) blob(WHITE, B(98, y, 104, h, 2)); if (h > 50) { put(INK, L(1.6, 150, y, 150, y + 30, 150, y + 58)); text("The Daily Mews", 150, y + 14, F13B, INK, CENTER); put(GREY, B(104, y + 20, 42, 32)); fish(127, y + 36, .8, 1, 0, BLUE); for (int i = 0; i < 5; i++) put(rgb(0xa9b0ba), B(155, y + 21 + i * 7, i == 4 ? 24 : 42, 3)); blob(toe(c), E(98, y + 32, 7, 8), E(202, y + 32, 7, 8)); } }
  blob(rgb(0xe0c890), E(150, 156, 70, 7)); blob(BLUE, T(72, 154, 228, 154, 218, 184, 82, 184)); if (t > 6.2f) bubble("Do you mind?!", 190, 100);
}
static void boxcar(float t, const Coat &c) {
  rect(0, 0, 320, 188, rgb(0xaee3f5)); put(GOLD, E(40, 32, 15)); for (int i = 0; i < 4; i++) { float x = 380 - fmodf(t * 90 + i * 110, 440); put(LEAF, E(x, 142, 60, 28)); blob(WOOD2, B(x - 4, 96, 8, 30)); blob(GREEN, E(x, 88, 21, 23)); } rect(0, 138, 320, 50, rgb(0x5a5a6a)); for (int i = 0; i < 5; i++) put(WHITE, B(360 - fmodf(t * 220 + i * 84, 420), 170, 40, 5, 2));
  float j = fabsf(sinf(t * 5)) * 2.5f, x = 146 + sinf(t * 1.1f) * 24; O o = look(t > 6 ? HAPPY : WIDE, 1, 0, sinf(t * 2) > .5f ? OH : CALM); o.tilt = -.06; sit(x - 6, 150 - j, 1.05, c, o);
  blob(rgb(0xd39a57), B(x - 62, 112 - j, 132, 46, 4)); blob(rgb(0xe8bd7c), T(x - 62, 112 - j, x - 78, 98 - j, x - 40, 98 - j, x - 30, 112 - j)); text("FAST CAR", x + 2, 144 - j, F17, RED, CENTER); blob(GOLD, E(x + 68, 126 - j, 6, 9)); put(0x55fff3b0, T(x + 74, 122, 330, 96, 330, 170, x + 74, 132)); paw(c, x + 16, 112 - j, x + 44, 104 - j); ring(DARK, x + 50, 100 - j, 12, 4);
  for (int k = -1; k < 2; k += 2) { blob(DARK, E(x + 4 + k * 40, 160, 15)); at(x + 4 + k * 40, 160, 1, 1, t * 12, [] { put(GREY, E(0, 0, 8)); put(DARK, L(2.4, -8, 0, 0, 0, 8, 0), L(2.4, 0, -8, 0, 0, 0, 8)); }); }
  text(fmodf(t, 1.4f) < .7f ? "VROOM" : "VROOOOM", x - 90, 84, F17, RED, CENTER);
}
static void gym(float t, const Coat &c) {
  room(0xf5c9a0, 0x6f7a8c); blob(rgb(0xbfe0ea), B(6, 5, 84, 46, 3)); text("NO PAIN", 48, 24, F15, INK, CENTER); text("NO TUNA", 48, 42, F15, INK, CENTER); bool dn = t > 5.4f; float sh = sinf(t * 11) * 1.8f, f = seg(t, 5.2, 5.5), by = dn ? 122 : mix(76, 122, f * f) + sinf(t * 5) * 3;
  auto bar = [&](float y, float r) { at(170, y, 1, 1, r, [] { blob(GREY, L(4, -88, 0, 0, 0, 88, 0)); for (int k = -1; k < 2; k += 2) { blob(rgb(0xf08ab4), E(k * 76, 0, 11, 25)); blob(rgb(0xe0a35c), E(k * 90, 0, 7, 16)); for (int i = 0; i < 3; i++) put(i % 2 ? WHITE : GOLD, E(k * 76 - 3 + i * 3, -12 + i * 11, 1.8)); } }); };
  shadow(170, 181, 44);
  if (!dn) { O o = look(SHUT, 0, 0, sinf(t * 5) > 0 ? YELL : CALM); o.up = true; bar(by, sinf(t * 5) * .06f); sit(170 + sh, 180, 1, c, o); for (int i = 0; i < 4; i++) { float k = fmodf(t * 1.2f + i * .25f, 1), d = i % 2 ? 1 : -1; put(BLUE, E(170 + d * (32 + k * 24), 104 - sinf(k * 3) * 16 + k * 14, 2.4, 4)); } text(t < 1.7f ? "ONE..." : t < 3.4f ? "ONE AND A HALF..." : "STILL ONE...", 228, 34, F17, RED, CENTER); }
  else { O o = look(DIZZY); o.sq = 1.3; loaf(170, 181, 1, c, o); bar(152, .05); if (t > 6.4f) bubble("See you next year.", 180, 92); else text("CLANG!", 238, 74, F27, RED, CENTER); }
}
static void dogbed(float t, const Coat &c) {
  room(0xe9dcc0, 0x8a6a5a); window(130, 14, 0x9bdcf2); float b = sinf(t * 2) * 1.5f; const Color DOG = rgb(0xc98a4a), EAR = rgb(0x7a4a2c);
  blob(TEAL, E(102, 168, 92, 18)); put(rgb(0x4aa8ac), E(102, 164, 76, 12)); text("DOG", 102, 183, F13B, WHITE, CENTER); O o = look(t > 5.6f ? HALF : SHUT, 1); o.tilt = .1; loaf(100, 166 + b * .3f, .62, c, o); if (t < 5.6f) text(fmodf(t, 2) < 1 ? "z" : "z Z z", 138, 112, F17, INK, CENTER);
  at(252, 176, 1, 1, sinf(t * 3) * .015f, [&] { blob(DOG, L(9, 40, -22, 60, -28, 54, -46 + sinf(t * 5) * 4)); blob(DOG, E(4, -26, 46, 27 + b * .5f)); put(rgb(0xe8c08a), E(4, -14, 28, 14)); blob(DOG, E(-24, -3, 13, 7), E(34, -3, 13, 7)); blob(EAR, E(-40, -52, 10, 21, .3), E(16, -52, 10, 21, -.3)); blob(DOG, E(-12, -58, 27, 24)); blob(rgb(0xe8c08a), E(-12, -46, 16, 12)); put(INK, E(-12, -52, 6, 4), L(2, -18, -42, -12, -47, -6, -42)); for (int k = -1; k < 2; k += 2) { put(WHITE, E(-12 + k * 10, -65, 6)); put(INK, E(-12 + k * 10 - 2, -64, 3)); put(INK, L(2, -12 + k * 16, -72, -12 + k * 10, -77, -12 + k * 6, -78)); } });
  blob(RED, E(256, 178, 27, 7)); text("CAT", 256, 183, F11, WHITE, CENTER); if (t > 2.4f && t < 5.4f) bubble("Excuse me...", 232, 90); if (t > 5.8f) bubble("No.", 126, 116);
}
static void gum(float t, const Coat &c) {
  room(0xc9f0e4, 0xc07a8a); frame(28, 22); float r = t < .8f ? 0 : mix(4, 50, ease(seg(t, .8, 4.6))), y = 180 - (t > 3 && t < 5 ? ease(seg(t, 3, 4.8)) * 24 : 0); bool pop = t > 5; const Color G = rgb(0xff8ac2);
  O o = look(pop ? (t > 6.4f ? HALF : WIDE) : t < .8f ? HAPPY : WIDE, 0, pop ? 0 : 1); o.cross = !pop && r > 20; shadow(150, 181, 34); sit(150, y, 1.15, c, o); float hy = y - 69;
  if (!pop && r > 0) { blob(G, E(150, hy + 14 + r * .55f, r + sinf(t * 5))); put(0xccffffff, E(150 - r * .4f, hy + 14 + r * .2f, r * .16f, r * .24f)); }
  if (pop) { blob(G, E(150, hy + 12, 30, 10), E(132, hy + 20, 9, 12), E(168, hy + 22, 8, 14), E(150, hy + 24, 8, 9)); put(G, E(150, hy + 12, 30, 10), L(5, 126, hy - 10, 130, hy, 134, hy + 10), L(5, 172, hy - 14, 170, hy, 166, hy + 10)); put(INK, L(2, 145, hy + 13, 150, hy + 16, 155, hy + 13)); if (t < 6.2f) { text("SPLAT!", 244, 76, F27, RED, CENTER); for (int i = 0; i < 8; i++) { float k = seg(t, 5, 5.6); put(G, E(150 + cosf(i * .8f) * (44 + k * 70), hy + 10 + sinf(i * .8f) * (30 + k * 50), 5 - k * 3)); } } }
  if (t > 6.5f) bubble("Again!", 188, 100);
}
static void domino(float t, const Coat &c) {
  room(0xd9d3f0, 0xa9744f); window(236, 16, 0x9bdcf2); static const Color K[] = {RED, GOLD, BLUE, LEAF}; float hit = t > 6.2f; O o = look(hit ? DIZZY : t > 1.2f ? HAPPY : OPEN, 1, .3); if (hit) o.sq = 1.15; shadow(84, 180, 32); sit(84, 180, 1.05, c, o);
  for (int i = 0; i < 11; i++) { float a = ease(seg(t, 1.2f + i * .16f, 1.6f + i * .16f)) * (i == 10 ? 1.5f : 1.12f); at(140 + i * 17, 182, 1, 1, a, [&] { blob(K[i % 4], B(-7, -34, 8, 34, 2)); put(WHITE, E(-3, -25, 1.6), E(-3, -10, 1.6)); }); }
  if (t < 1.6f) { float k = seg(t, .9, 1.2); paw(c, 102, 130, mix(110, 130, k), 150); } if (t > 2 && t < 3.4f) text("click click click", 220, 120, F15, INK, CENTER); if (t > 4 && t < 6) bubble("I am so good at this.", 110, 100);
  float g = t < 4.6f ? 0 : seg(t, 5.6, 6.2), in = ease(seg(t, 4.4, 5)); if (t > 4.4f) at(mix(-30, 14, in), 184, 1, 1, g * g * .62f, [&] { blob(RED, B(-10, -164, 24, 164, 4)); for (int i = 0; i < 5; i++) put(WHITE, E(2, -146 + i * 30, 4)); }); if (hit && t < 7.4f) text("BONK!", 190, 66, F27, RED, CENTER);
}
static void fan(float t, const Coat &c) {
  room(0xffe0d0, 0x8fa3b8); blob(GREY, B(50, 120, 10, 56, 3), E(55, 178, 30, 7)); float pw = t > 4.5f ? 2.4 : 1; blob(WHITE, E(55, 92, 42)); at(55, 92, 1, 1, t * 11 * pw, [] { for (int i = 0; i < 3; i++) at(0, 0, 1, 1, i * 2.094f, [] { put(BLUE, E(0, -20, 11, 18, .4)); }); put(DARK, E(0, 0, 7)); }); for (int i = 1; i < 4; i++) ring(rgb(0xa9b0ba), 55, 92, i * 13, 1.5);
  for (int i = 0; i < 7; i++) { float k = fmodf(t * 1.3f * pw + i * .29f, 1), y = 62 + i * 14; put(0xccffffff, L(3, 100 + k * 210, y, 116 + k * 210, y - 7, 134 + k * 210, y)); }
  float s = t > 5.8f ? seg(t, 5.8, 6.6) : 0, x = 204 + s * s * 180; O o = look(pw > 2 ? SHUT : HAPPY, 0, 0, YELL); o.tilt = .12f * pw + sinf(t * 11) * .03f; o.flat = pw > 2; o.rot = s * .5f; if (s < 1) { shadow(x, 180, 32); sit(x, 180, 1.15, c, o); }
  const char *A = "AaAaAaAaAa"; for (int i = 0; i < 9; i++) if (s < .2f) text(A + i, 178 + i * 14, 40 + sinf(t * 5 + i) * 7, i % 2 ? F17 : F22, RED, LEFT, 1); if (t > 6.8f) bubble("worth it", 262, 130);
}
static void prank(float t, const Coat &c) {
  room(0xcfd8f0, 0x9c6a4f); frame(40, 22); blob(RED, E(130, 178, 82, 11)); bool up = t > 6.3f; O o = look(up ? (t > 7 ? HAPPY : OPEN) : SHUT); loaf(130, 174 + sinf(t * 2), 1.15, c, o); float hx = 130, hy = 174 + sinf(t * 2) - 48;
  if (t > 2.9f) mustache(hx, hy + 11, 1.15 * seg(t, 2.9, 3.4)); if (t > 3.8f) { ring(INK, hx - 13, hy - 1, 12, 2.4); if (t > 4.2f) { ring(INK, hx + 13, hy - 1, 12, 2.4); } }
  float mx = t < 2.6f ? mix(350, 190, ease(seg(t, .8, 2.6))) : t < 4.8f ? 190 : mix(190, 360, seg(t, 4.8, 6)), my = 180 - (t > 2.6f && t < 4.8f ? 32 : 0); bool wk = t < 2.6f || t > 4.8f; if (my < 180) blob(rgb(0xd39a57), B(172, 149, 38, 32, 2)); mouse(mx, my - (wk ? fabsf(sinf(t * 5)) * 4 : 0), 1.15, t < 4.8f ? -1 : 1);
  if (t > .8f && t < 4.8f) { float w = wk ? 0 : sinf(t * 11) * 4; blob(DARK, L(5, mx - 16, my - 16, mx - 24, my - 22, mx - 32 + w, my - 26 + w)); } if (t < 6.2f) text(fmodf(t, 2) < 1 ? "z" : "z Z", 176, 86, F22, INK, CENTER); if (t > 4.9f && t < 6.2f) text("hee hee", mx - 16, 132, F13B, INK, CENTER); if (t > 7) bubble("I feel fancy today.", 170, 104);
}
static void disguise(float t, const Coat &c) {
  room(0xbfe6ea, 0x8a6a5a); blob(WHITE, B(182, 12, 122, 30, 5)); text("FISH SHOP", 243, 34, F17, TEAL, CENTER); blob(WHITE, B(176, 112, 150, 14, 3)); blob(BLUE, B(180, 126, 150, 62)); for (int i = 0; i < 4; i++) put(WHITE, B(196 + i * 34, 126, 14, 62));
  for (int i = 0; i < 3; i++) { bool hop = i == 1 && t > 5.2f; fish(212 + i * 38, 101 - (hop ? fabsf(sinf(t * 5)) * 12 : 0), .85, -1, hop ? sinf(t * 5) * .3f : 0, i == 1 ? GOLD : i ? BLUE : RED); }
  bool slip = t > 4.6f; float sl = ease(seg(t, 4.6, 5)); O o = look(slip ? WIDE : OPEN, slip ? 0 : 1); shadow(96, 180, 32); sit(96, 180, 1.2, c, o); blob(rgb(0x6a5a4a), T(70, 142, 122, 142, 132, 178, 60, 178)); put(GOLD, E(96, 152, 2.4), E(96, 164, 2.4)); blob(toe(c), E(84, 180, 10, 6), E(108, 180, 10, 6)); mustache(96 + sl * 12, 122 + sl * 20, 1.4, rgb(0x6d4526));
  at(96, 84, 1, 1, sl * .5f, [&] { blob(DARK, B(-20 + sl * 12, -42, 40, 38, 3), B(-32 + sl * 12, -8, 64, 7, 3)); put(RED, B(-20 + sl * 12, -16, 40, 7)); }); if (t < 2.4f) bubble("One fish, please.", 122, 82); else if (t < 4.5f) bubble("I am a human.", 122, 82); else if (t > 5.4f) bubble("...meow.", 134, 82);
}
static void snowcat(float t, const Coat &c) {
  rect(0, 0, 320, 188, rgb(0xa9cfe8)); put(WHITE, E(70, 178, 150, 44), E(270, 184, 130, 40)); rect(0, 170, 320, 18, WHITE); for (int k = 0; k < 2; k++) { float x = k ? 282 : 40; blob(rgb(0x2f7d4a), T(x - 26, 142, x + 26, 142, x, 84)); put(WHITE, T(x - 9, 102, x + 9, 102, x, 82)); }
  bool out = t > 5; float sh = t > 3.6f && !out ? sinf(t * 11) * 2.4f : 0, x = 160 + sh; const Color SN = rgb(0xf4faff);
  if (!out) { blob(SN, T(x - 26, 66, x - 22, 36, x - 6, 52), T(x + 26, 66, x + 22, 36, x + 6, 52), E(x, 150, 44, 32), E(x, 106, 33, 27), E(x, 70, 27, 23)); put(SN, E(x, 70, 27, 23)); put(INK, E(x - 10, 66, 3), E(x + 10, 66, 3), E(x, 100, 2.6), E(x, 112, 2.6)); blob(rgb(0xf0782c), T(x - 3, 73, x + 3, 79, x + 25, 78)); blob(RED, B(x - 26, 88, 52, 8, 4), B(x + 10, 92, 9, 25, 3)); blob(WOOD2, L(3, x - 32, 104, x - 48, 96, x - 60, 84), L(3, x + 32, 104, x + 48, 96, x + 60, 86)); if (t > 2.8f && t < 3.6f) text("ah...", 232, 66, F17, INK, CENTER); if (t > 3.6f) text("AAAH...", 242, 62, F22, INK, CENTER); }
  else { O o = look(t < 5.7f ? SHUT : HALF, 0, 0, t < 5.7f ? YELL : CALM); blob(SN, E(160, 176, 58, 14)); sit(160, 176, 1.15, c, o); blob(SN, E(160, 82, 21, 8), E(156, 75, 13, 8)); put(SN, E(160, 82, 20, 7)); blob(RED, B(136, 128, 48, 9, 4)); for (int i = 0; i < 14; i++) { float k = seg(t, 5, 5.9), a = i * .45f; if (k < 1) blob(SN, E(160 + cosf(a) * k * 170, 110 - sinf(a) * k * 100 + k * k * 60, 10 - k * 5)); } if (t < 6) text("CHOO!", 160, 38, F27, RED, CENTER); if (t > 6.4f) bubble("I was hiding.", 196, 104); }
  for (int i = 0; i < 18; i++) put(WHITE, E(fmodf(i * 53 + sinf(t + i) * 8, 320), fmodf(i * 37 + t * 26, 188), 2));
}
static void toes(float t, const Coat &c) {
  room(0x2f3560, 0x403a5c); window(20, 16, 0x1b2150); put(rgb(0xffe98a), E(40, 32, 6)); bool yow = t > 4.4f; float j = yow ? fabsf(sinf((t - 4.4f) * 5)) * 16 * expf(-(t - 4.4f)) : 0, w = sinf(t * 6) * (yow ? 0 : .3f);
  blob(WOOD2, B(296, 84, 14, 96, 4), B(-10, 130, 312, 34, 4)); blob(WHITE, B(-8, 112, 300, 26, 8)); for (int k = -1; k < 2; k += 2) at(262 + k * 11, 116 - j, 1, 1, w * k, [&] { blob(SKIN, B(-9, -44, 18, 44, 8), E(-7, -45, 4), E(0, -47, 4), E(7, -45, 4)); }); blob(rgb(0x5a8fd0), B(-12, 102 - j, 266, 50, 14)); for (int i = 0; i < 9; i++) put(rgb(0xbcd8f5), E(10 + i * 27, 124 - j + (i % 2) * 14, 4));
  O o = look(WIDE, 1); if (t < 3.8f) { float b = t > 1.6f ? sinf(t * 11) * 2 : 0; sit(120 + b, 106, .95, c, o); if (t < 1.6f) text("wiggle wiggle", 252, 52, F13B, WHITE, CENTER); else if (t > 2) text("...", 160, 40, F27, WHITE, CENTER); }
  else if (!yow) { float k = seg(t, 3.8, 4.4); o.run = 1.2; o.rot = -.3 + k * .6; side(mix(120, 214, k), 104 - sinf(k * 3.1f) * 42, .95, 1, c, o); }
  else { o = look(HAPPY); o.tilt = sinf(t * 5) * .1f; paw(c, 232, 86 - j, 256, 72 - j); head(224, 76 - j, .95, c, o); if (t < 6) text("YOWWW!", 146, 40, F27, RED, CENTER); else bubble("Got the monsters!", 84, 86); }
}
static void spaghetti(float t, const Coat &c) {
  room(0xf5d6c0, 0x7a5a6a); for (int i = 0; i < 9; i++) for (int k = 0; k < 2; k++) put((i + k) % 2 ? WHITE : RED, B(i * 40 - 10, 144 + k * 22, 40, 22)); put(INK, B(-2, 142, 324, 2)); const Color N = rgb(0xf5d877), SA = rgb(0xd9402a); float k = seg(t, 1, 5.2); bool whip = t > 5.2f, end = t > 6.2f;
  O o = look(whip && !end ? SHUT : end ? HAPPY : WIDE, 0, .8, whip ? CALM : OH); o.cross = !whip; if (!whip) o.sq = 1 + sinf(t * 5) * .015f; sit(160, 172, 1.35, c, o); put(SA, E(142, 104, 9, 6), E(178, 105, 8, 6), E(160, 111, 13, 5)); put(INK, E(160, 107, 4, end ? 1 : 3));
  if (!whip) blob(N, L(4, 160, 109, 166 + sinf(t * 5) * 7, 124, 160 + sinf(t * 5) * 5, 146)); else if (!end) { float q = seg(t, 5.2, 5.6); blob(N, L(4, 160, 108, 190, mix(140, 70, q), mix(190, 166, q), mix(150, 78, q))); }
  if (k < 1) blob(N, E(160, 150, 40 - k * 20, 13 - k * 7)); if (k < 1) { put(rgb(0xd9b850), L(2, 134 + k * 14, 148, 150, 138, 166, 149), L(2, 154, 150, 170, 138, 186 - k * 14, 149)); if (k < .6f) blob(SA, E(160, 141, 17, 6)); } blob(WHITE, T(110, 148, 210, 148, 192, 176, 128, 176)); put(BLUE, B(116, 152, 88, 4)); if (k < .3f) blob(rgb(0x8a4a2c), E(150, 137, 7), E(170, 138, 7));
  if (!whip && t > 1) text("SLUUUUURP", 160, 32 + sinf(t * 11) * 2, F22, RED, CENTER); if (whip && t < 6.1f) text("THWIP!", 246, 70, F22, RED, CENTER); if (end) bubble("Got sauce?", 200, 74);
}
static void wetfloor(float t, const Coat &c) {
  room(0xd3f0ea, 0x8fc4d8); frame(150, 20); for (int i = 0; i < 5; i++) put(0x88ffffff, E(30 + i * 66, 174 + i % 2 * 8, 24, 3)); blob(GOLD, T(26, 176, 38, 128, 54, 128, 66, 176)); text("!", 46, 168, F27, INK, CENTER);
  if (t < 2.4f) { float x = mix(-70, 400, seg(t, .3, 2.4)); O o = look(WIDE, 1, 0, OH); o.still = true; o.rot = sinf(t * 5) * .12f; side(x, 180, 1.1, 1, c, o); if (t > .6f) text("WHEEEEE!", 160, 88, F27, RED, CENTER); }
  else if (t < 4.6f) { float k = seg(t, 2.6, 4.4), x = mix(400, -80, k); O o = look(DIZZY); at(x, 150, 1, 1, -k * 16, [&] { loaf(0, 18, 1, c, o); }); if (k > .1f) text("eeeeeeeW!", 160, 88, F27, RED, CENTER); }
  else if (t < 5.4f) { text("CRASH!", 70, 94, F27, RED, CENTER); for (int i = 0; i < 5; i++) star(20 + i * 24, 122 + (i % 2) * 22, 8, GOLD); }
  else { shadow(170, 180, 34); O o = look(HALF); sit(170, 180, 1.15, c, o); at(170, 104, 1, 1, .12, [] { blob(GREY, T(-32, -4, 32, -4, 25, -48, -25, -48)); put(WHITE, B(-20, -42, 6, 32, 3)); blob(DARK, L(2.5, -31, -6, 0, 22, 31, -6)); }); if (t > 6) bubble("Again!", 206, 110); }
}
static void potato(float t, const Coat &c) {
  room(0xf5e08a, 0xa9744f); blob(WOOD, B(-6, 146, 332, 14, 4)); put(WOOD2, B(0, 161, 320, 28)); blob(WHITE, B(98, 8, 124, 40, 5)); bool lost = t > 5.4f; text("CAT", 130, 25, F13B, INK, CENTER); text("POTATO", 186, 25, F13B, INK, CENTER); text("0", 130, 43, F17, INK, CENTER); text(lost ? "48" : "47", 186, 43, F17, lost ? RED : INK, CENTER);
  float s = t > 2.5f && !lost ? sinf(t * 11) * seg(t, 2.5, 5.4) * 2 : 0; O o = look(lost ? (t < 5.8f ? SHUT : t < 7 ? WIDE : HALF) : WIDE, 1); o.mouth = lost && t > 5.8f && t < 7 ? OH : CALM; sit(88 + s, 147, 1.1, c, o); const Color P = rgb(0xc99a5c); blob(P, E(226, 116, 34, 30, .3)); put(rgb(0xa87a40), E(210, 132, 3, 2), E(242, 130, 3, 2), E(238, 98, 2.5), E(222, 140, 3, 2)); for (int k = -1; k < 2; k += 2) { blob(WHITE, E(218 + k * 11, 108, 9.5)); put(INK, E(215 + k * 11, 110, 4.2)); } put(INK, L(2, 212, 127, 219, 128, 226, 127));
  if (!lost && t > 1) { put(RED, L(2, 122, 74, 150, 76, 196, 104)); put(RED, L(2, 122, 84, 150, 90, 196, 112)); } if (t > 5.4f && t < 6.4f) text("BLINK!", 172, 80, F22, RED, CENTER); if (t > 6.6f) bubble("Best of 100?", 122, 96);
}
static void homework(float t, const Coat &c) {
  const uint32_t WALL = 0xcfe8dc; room(WALL, 0xb07a52); int b = t < 1 ? 0 : (int)((t - 1) / .9f) + 1; if (b > 5) b = 5; bool done = t > 5.6f; float ch = done ? 0 : sinf(t * 5);
  if (!done) { blob(WHITE, B(168, 24, 116, 124, 3)); text("My homework", 226, 44, F13B, INK, CENTER); text("2 + 2 = 4", 180, 68, F13, INK); text("3 + 5 = 8", 180, 88, F13, INK); text("9 - 2 = fish", 180, 108, F13, INK); text("A+", 262, 138, F22, RED, CENTER); static const float X[] = {166, 172, 184, 186, 222}, Y[] = {118, 84, 142, 106, 134}, R[] = {21, 20, 22, 25, 25}; for (int i = 0; i < b; i++) put(rgb(WALL), E(X[i], Y[i], R[i]), E(X[i] - 14, Y[i] + 4, R[i] * .8f)); rect(0, 153, 320, 5, CREAM); }
  O o = look(done ? OPEN : HAPPY, done ? -1 : 0, done ? -1 : 0, ch > 0 ? OH : CALM); shadow(108, 180, 34); sit(108, 180, 1.2, c, o); if (done) { blob(WHITE, T(104, 122, 126, 118, 130, 134, 112, 136)); text("A+", 118, 132, F11, RED, CENTER); } for (int i = 0; i < 6; i++) blob(WHITE, T(170 + i * 20, 180, 178 + i * 20, 176, 182 + i * 20, 183)); if (!done && t > 1) text("chomp chomp", 100, 58, F13B, INK, CENTER); if (t > 6) bubble("The dog ate it.", 140, 90);
}
static void jar(float t, const Coat &c) {
  room(0xe4d3f2, 0xb98a63); window(24, 16, 0x9bdcf2); blob(WOOD, B(60, 172, 220, 22, 4)); float k = ease(seg(t, .4, 3)); Color a = rgb(c.a); if (t < 3) { blob(a, L(24, 172, -20, 174 + sinf(t * 5) * 5, 40, 170, mix(166, 90, k))); blob(limb(c), L(8, 172, 8, 200, 6, 206 + sinf(t * 5) * 6, 26)); }
  Shape J = B(116, 66, 108, 106, 16); blob(rgb(0xe6f7fb), J); inside(J, [&] { float y = mix(172, 74, k); put(a, B(110, y, 120, 110)); if (c.p == Coat::TABBY) for (int i = 0; i < 4; i++) put(rgb(c.b), L(5, 116, y + 20 + i * 20, 130, y + 25 + i * 20, 142, y + 19 + i * 20), L(5, 224, y + 20 + i * 20, 210, y + 25 + i * 20, 198, y + 19 + i * 20)); if (c.p == Coat::TUX) put(WHITE, E(170, y + 70, 28, 46)); if (c.p == Coat::PATCH) { put(rgb(c.b), E(206, y + 34, 24, 20)); put(rgb(c.d), E(134, y + 70, 24, 20)); } });
  if (t > 3) { float u = ease(seg(t, 3, 3.3)); O o = look(t > 6 ? HAPPY : HALF, sinf(t)); head(170, mix(110, 54, u), 1.25, c, o); if (u == 1) blob(toe(c), E(138, 150, 11, 8), E(202, 150, 11, 8)); }
  put(0x99ffffff, L(7, 128, 84, 125, 118, 128, 152)); put(INK, L(3, 118, 72, 170, 76, 222, 72)); if (t < 2.8f) text("glub glub glub", 274, 96, F13B, INK, CENTER); if (t > 4) { blob(CREAM, B(144, 112, 54, 24, 3)); text("CAT", 171, 129, F15, RED, CENTER); } if (t > 5) bubble("Shake well.", 206, 40);
}

/* ---------- Rare ---------- */
static void pirate(float t, const Coat &c) {
  rect(0, 0, 320, 188, rgb(0x8fd8ee)); put(GOLD, E(48, 38, 18)); put(WHITE, E(250, 36, 28, 10), E(270, 30, 18, 11)); for (int i = 0; i < 9; i++) put(rgb(0x3a9cc0), E(i * 44 - fmodf(t * 20, 44), 150, 28, 16)); rect(0, 150, 320, 38, rgb(0x3a9cc0));
  at(160, 176, 1, 1, sinf(t * 1.5f) * .05f, [&] {
    blob(WOOD2, B(56, -172, 8, 140)); blob(DARK, B(64, -168, 54 + sinf(t * 4) * 3, 36, 2)); fish(90, -150, .8, 1, 0, WHITE); blob(WOOD, T(-120, -40, 132, -40, 104, 12, -92, 12)); put(WOOD2, B(-110, -24, 224, 4), B(-102, -8, 208, 4)); O o = look(OPEN, sinf(t)); o.mouth = fmodf(t, 3) > 2 ? YELL : CALM; at(-20, -36, 1, 1, 0, [&] { sit(0, 0, 1.15, c, o); });
    float hy = -105; put(INK, E(-6.5f, hy - 2, 10, 9), L(2.4, -48, hy - 14, -20, hy - 12, 6, hy - 10)); blob(DARK, T(-60, hy - 16, -46, hy - 40, -20, hy - 50, 6, hy - 40, 20, hy - 16, -20, hy - 24)); fish(-20, hy - 33, .55, 1, 0, WHITE);
    blob(GREY, L(4, 12, -76, 30, -84, 40, -100)); ring(GREY, 34, -106, 8, 4); blob(WOOD2, E(12, -74, 8)); blob(LEAF, E(-52, -88, 9, 11), E(-52, -102, 8)); blob(GOLD, T(-60, -104, -69, -100, -60, -98)); put(INK, E(-54, -104, 1.6)); });
  for (int i = 0; i < 9; i++) put(rgb(0x2a86ac), E(i * 44 + fmodf(t * 26, 44) - 20, 190, 27, 15)); if (fmodf(t, 3) > 2) text("YARRR!", 46, 92, F22, RED, CENTER); else if (t > 6) bubble("Where is the tuna map?", 170, 92);
}
static void ninja(float t, const Coat &c) {
  rect(0, 0, 320, 188, rgb(0x1f2350)); put(rgb(0xffe98a), E(236, 54, 34)); for (int i = 0; i < 20; i++) put(WHITE, E((i * 67) % 320, (i * 31) % 90, 1)); for (int i = 0; i < 3; i++) blob(rgb(0x8a3a4a), T(i * 116 - 40, 170, i * 116 - 14, 144, i * 116 + 66, 144, i * 116 + 92, 170)); rect(0, 168, 320, 20, rgb(0x5a2a3a));
  static const float X[] = {70, 250, 150, 215}; int n = (int)(t / 2); if (n > 3) n = 3; float u = t - n * 2, x = X[n]; bool vis = u > .3f && (u < 1.75f || n == 3); auto face = [&](float hx, float hy, float s) { at(hx, hy, s, s, 0, [&] { put(DARK, B(-26, 6, 52, 15, 7), B(-25, -20, 50, 11, 5)); blob(RED, B(-27, -15, 54, 7, 3)); blob(RED, L(4, 26, -12, 40, -14 + sinf(t * 5) * 5, 52, -8 + sinf(t * 5) * 6)); }); };
  if (vis) { Coat k = c; O o = look(n == 3 && t > 7 ? HAPPY : HALF, n % 2 ? -1 : 1); sit(x, 146, 1.1, k, o); blob(DARK, B(x - 23, 110, 46, 24, 8)); put(RED, B(x - 23, 122, 46, 5)); blob(toe(c), E(x - 9, 143, 9, 6), E(x + 9, 143, 9, 6)); face(x, 80, 1.1); }
  float p = u < .6f ? u / .6f : u > 1.7f && n < 3 ? 1 - (u - 1.7f) / .3f : 2; if (p < 1.5f) for (int i = 0; i < 7; i++) put(rgb(0xc9c4e0), E(x + cosf(i * .9f) * 26 * p, 108 + sinf(i * .9f) * 30 * p, 22 * (1 - p * .75f)));
  if (n < 3 && u > .7f && u < 1.7f) { float q = (u - .7f), d = n % 2 ? -1 : 1; at(x + d * (30 + q * 260), 100, 1, 1, t * 20, [] { star(0, 0, 13, GREY); put(DARK, E(0, 0, 3)); }); } if (u < .7f && n) text("POOF!", x, 40, F22, GOLD, CENTER); if (t > 6.8f) bubble("You saw nothing.", 60, 70);
}
static void dino(float t, const Coat &c) {
  rect(0, 0, 320, 188, rgb(0xffc98a)); put(rgb(0xff9a6b), E(60, 60, 30)); rect(0, 164, 320, 24, rgb(0x6f7a8c)); float st = fabsf(sinf(t * 3)), sh = st < .15f ? 2 : 0, x = 100 + t * 9; static const Color K[] = {BLUE, RED, GOLD, TEAL}; const Color G = rgb(0x63b04a), G2 = rgb(0x3f8a34);
  for (int i = 0; i < 4; i++) { float bx = 176 + i * 38, h = 54 + (i * 29) % 40, f = seg(t, 2 + i * 1.5f, 2.6 + i * 1.5f); at(bx + 30, 166 + sh, 1, 1, f * f * 1.3f, [&] { blob(K[i], B(-32, -h, 30, h, 2)); for (int q = 0; q < 6; q++) if (h > 24 + q / 2 * 17) put(rgb(0xfff3b0), B(-27 + q % 2 * 12, -h + 7 + q / 2 * 17, 8, 10)); }); }
  at(x, 180 - st * 8 + sh, 1, 1, sinf(t * 3) * .07f, [&] { blob(G, L(20, -14, -18, -50, -8, -74, -20 + sinf(t * 3) * 6)); for (int i = 0; i < 4; i++) blob(GOLD, T(-30 - i * 3, -46 - i * 20, -46 - i * 2, -56 - i * 21, -25 - i * 2, -62 - i * 20)); blob(G, E(-16, -5, 14, 8), E(16, -5, 14, 8), E(0, -36, 33, 36)); put(rgb(0xd8ec9c), E(4, -32, 20, 26)); blob(G, L(9, 20, -52, 34, -52, 38, -44), L(9, -4, -50, 6, -46, 12, -38)); blob(G, E(0, -86, 40, 36)); put(G2, E(-14, -116, 4), E(14, -116, 4)); blob(WHITE, T(-26, -112, -20, -112, -23, -104), T(-12, -117, -6, -117, -9, -108), T(6, -117, 12, -117, 9, -108), T(20, -112, 26, -112, 23, -104)); O o = look(HAPPY, 1, 0, sinf(t * 3) > .3f ? YELL : CALM); if (o.mouth == YELL) o.eyes = WIDE; head(0, -80, .95, c, o); });
  if (sinf(t * 3) > .3f) text(t < 4 ? "RAWR!" : "RAWR-MEOW!", 226, 42, F27, RED, CENTER);
}
static void mermaid(float t, const Coat &c) {
  rect(0, 0, 320, 188, rgb(0x2f8fb8)); put(0x22ffffff, T(40, -4, 90, -4, 30, 190, -40, 190), T(180, -4, 230, -4, 200, 190, 120, 190)); put(rgb(0xe8d29a), E(80, 192, 150, 26), E(270, 194, 120, 30)); for (int i = 0; i < 4; i++) { float x = 22 + i * 88 + (i > 1) * 10; put(rgb(0x2f9a6a), L(7, x, 186, x + 12 + sinf(t * 1.5f + i) * 9, 156, x + sinf(t * 1.5f + i) * 14, 122)); } blob(rgb(0xf08a7a), L(7, 284, 180, 282, 160, 270, 146), L(7, 284, 166, 292, 154, 298, 142));
  float y = 92 + sinf(t * 1.6f) * 9, w = sinf(t * 3.2f); const Color S = rgb(0x46c8a8); at(140, y, 1, 1, -.15 + sinf(t * 1.6f) * .06f, [&] { blob(rgb(0x7ae0c8), T(66, 48 + w * 9, 98, 26 + w * 18, 90, 52 + w * 14, 96, 78 + w * 14)); blob(S, L(34, 0, 32, 34, 58, 58, 46 + w * 8)); for (int i = 0; i < 6; i++) put(rgb(0x2fa088), L(2, 4 + i * 9, 38 + i * 2, 8 + i * 9, 45 + i * 2, 13 + i * 9, 38 + i * 2)); blob(rgb(c.a), E(0, 18, 21, 22)); star(0, 12, 9, GOLD); paw(c, 16, 12, 44, -8 + w * 8); paw(c, -16, 12, -40, 24 - w * 6); O o = look(OPEN, w); o.eyes = t > 5 ? HAPPY : OPEN; head(0, -20, 1.1, c, o); star(20, -42, 11, RED); });
  for (int i = 0; i < 4; i++) { float x = fmodf(t * 34 + i * 96, 380) - 30; fish(i % 2 ? 320 - x : x, 30 + i * 42, .6, i % 2 ? -1 : 1, 0, i % 2 ? GOLD : RED); } for (int i = 0; i < 8; i++) { float k = fmodf(t * .35f + i * .13f, 1); ring(WHITE, 150 + i * 21 + sinf(t * 3 + i) * 5, 190 - k * 200, 3 + i % 3 * 2, 1.4); } if (t > 5.4f) bubble("The snacks swim here!", 172, 62);
}
static void king(float t, const Coat &c) {
  room(0x7a3a6a, 0x4a2a4a); for (int k = -1; k < 2; k += 2) { blob(RED, T(160 + k * 164, -4, 160 + k * 112, -4, 160 + k * 128, 60, 160 + k * 164, 150)); put(GOLD, L(4, 160 + k * 112, 0, 160 + k * 118, 40, 160 + k * 162, 148)); } blob(GOLD, B(108, 22, 104, 154, 22)); blob(RED, B(118, 34, 84, 130, 14)); blob(GOLD, E(108, 26, 9), E(212, 26, 9), B(92, 122, 24, 54, 6), B(204, 122, 24, 54, 6)); put(rgb(0xb82f52), B(70, 176, 180, 12));
  bool cmd = fmodf(t, 4.5f) > 2.4f; O o = look(HALF, sinf(t * .8f), .3, cmd ? OH : CALM); sit(160, 172, 1.15, c, o); blob(WHITE, L(12, 134, 128, 160, 146, 186, 128)); for (int i = 0; i < 4; i++) put(INK, E(140 + i * 13, 135 + (i % 3 ? 3 : 0), 1.6)); crown(160, 85, 1.1); blob(GOLD, L(4, 214, 164, 214, 130, 214, 96)); fish(214, 88, .8, 1, 0, BLUE); blob(toe(c), E(212, 128, 8, 7));
  for (int k = -1; k < 2; k += 2) { float b = cmd ? 0 : fabsf(sinf(t * 5)) * 5; mouse(160 + k * 118, 184 - b, 1.1, -k); at(160 + k * 104, 150 - b, 1, 1, 0, [] { blob(GREY, E(0, 6, 17, 4)); }); fish(160 + k * 104, 149 - b, .65, k, 0, rgb(0xf7a23b)); } if (cmd) bubble(t < 4.5f ? "MORE TUNA!" : "And a nap.", 186, 78);
}
static void ufo(float t, const Coat &c) {
  rect(0, 0, 320, 188, rgb(0x1a1f4a)); for (int i = 0; i < 28; i++) put(WHITE, E((i * 97) % 320, (i * 59) % 125, i % 4 ? .9 : 1.6)); put(rgb(0x2f5a4a), E(70, 194, 170, 34), E(270, 196, 130, 30)); blob(rgb(0xb8503a), B(20, 132, 44, 34)); blob(DARK, T(14, 134, 42, 112, 70, 134)); float up = ease(seg(t, 1.6, 4.4)); bool in = t > 4.6f; float x = in ? 170 + sinf((t - 4.6f) * 2) * 86 * seg(t, 4.6, 5.6) : mix(-60, 170, ease(seg(t, 0, 1.3))), y = 50 + sinf(t * 3) * 4;
  if (t > 1.3f && !in) { put(0x668fff9a, T(x - 20, y + 14, x + 20, y + 14, x + 54, 180, x - 54, 180)); O o = look(WIDE, 0, -1, OH); o.up = up > .1f && up < .6f; at(170, mix(150, 78, up), 1, 1, up * .8f + sinf(t * 5) * .1f * up, [&] { sit(0, 30, mix(1, .4, up), c, o); }); } else if (!in) sit(170, 180, 1, c, look(OPEN, -1, -1));
  blob(0xFFcdeefa, E(x, y - 6, 34, 30)); if (in) { head(x, y - 17, .8, c, look(HAPPY)); crown(x, y - 34, .5); } else { blob(LEAF, E(x, y - 10, 15, 14)); put(INK, E(x - 6, y - 11, 4, 6, .3), E(x + 6, y - 11, 4, 6, -.3)); } put(0x55ffffff, E(x - 14, y - 20, 6, 9, .5)); blob(GREY, E(x, y + 9, 66, 14)); for (int i = 0; i < 5; i++) put((int)(t * 6 + i) % 2 ? GOLD : RED, E(x - 44 + i * 22, y + 11, 4));
  if (in) { float f = seg(t, 4.8, 5.5); at(mix(170, 226, f), mix(70, 178, f * f), 1, 1, f * 6.28f, [&] { blob(LEAF, E(0, -10, 11, 13), E(0, -30, 15, 14)); put(INK, E(-6, -31, 4, 6, .3), E(6, -31, 4, 6, -.3), L(2, -4, -21, 0, -24, 4, -21)); }); if (t > 6) bubble("Hey! My ship!", 236, 144); }
}
#endif
