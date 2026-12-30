// film.hpp : a tiny three-scene film, 8 seconds. Replace it with your story.
// 30 frames = 1 second. Metres: x right, y away from the camera, z up.
#pragma once
#include "people.hpp"
namespace filme {
const int NF = 240;   // use the number that "film.sh voice" prints
// ---- S01: the walk home, seen from behind
inline V3 p1(double q) { double y = 3.2 + q * .036; return {c_trilha(y), y, h_trilha(c_trilha(y), y)}; }     // .036 m per frame = a calm walk
inline void w1(Mundo& m) { lugar_trilha(m); luz_anda(m, p1); }                                              // the place, plus lantern light that follows
inline void s1(Quadro& Q, int q) { com_luz(Q, q, p1(q), 2, [](Canvas& c, int v, Br l) { hero(c, v, CALMO, l); }, {.passo = ph(p1(q).y)}); }
// ---- S02: at the shrine
inline void w2(Mundo& m) { lugar_mandir(m); }
inline void s2(Quadro& Q, int q) { com_luz(Q, q, {-.55, .55, .02}, 1, [q](Canvas& c, int v, Br l) { hero(c, v, q < 130 ? CALMO : SUSTO, l); }); }
// ---- S03: grandmother speaks
inline void w3(Mundo& m) { lugar_casa(m); m.luz({-.4, 1.6, 1.7}, 7, "#FFC890", .2); }
inline void s3(Quadro& Q, int q) {
  an(Q, q, {-.92, 2.9, .40}, .0021, 3, [q](Canvas& c) { dadi(c, 1, fala(q, 170, 225) ? FELIZ : CALMO); });    // an(): a person who breathes and blinks. fala(): the mouth moves
  an(Q, q, {-.10, 2.95, .40}, .0021, 5, [q](Canvas& c) { hero(c, 0, q > 205 ? FELIZ : CALMO); });
}
// ---- the cut list. Camera keys: {frame, where it stands, where it looks, lens}. It must always move.
inline vector<Clipe> scenes() { return {
  scene("S01", 0, 90, {{0, {.55, -3.6, 1.7}, {-.65, 6, 1.85}, 1000}, {90, {.15, -2.4, 2.4}, {-.65, 6, 1.75}, 1000}}, L_LUA2, NIGHT, w1, s1, 7, 8),
  scene("S02", 90, 165, {{90, {-.25, -4.6, 1.30}, {.10, 1.6, 1.45}, 1300}, {165, {-.45, -3.0, 1.20}, {-.15, 1.4, 1.30}, 1450}}, L_LUA2, NIGHT, w2, s2, 5.2, 3.6),
  scene("S03", 165, 240, {{165, {.05, -1.9, 1.60}, {-.50, 3, 1.35}, 2300}, {240, {-.45, -1.2, 1.45}, {-.52, 3, 1.32}, 2500}}, L_LUA2, NIGHT, w3, s3, 4.9, 4.1),
}; }
// ---- cast stills for approval: three views, then faces. Not part of the film
inline vector<Clipe> study() {
  auto K = [](string n, int a, function<void(Quadro&, int)> s) { return scene(n, a, a + 60, {{double(a), {0, -5.2, 1.15}, {0, 0, .92}, 1900}, {a + 60., {.05, -5.1, 1.15}, {0, 0, .92}, 1900}}, L_DIA, DAY, [](Mundo& m) { lugar_obra(m); }, s, 5.2, 5.1); };
  auto row = [](function<void(Canvas&, int)> f) { return [f](Quadro& Q, int q) { for (int i = 0; i < 3; i++) an(Q, 10, {(i - 1) * .88, 0, .02}, .0021, i, [=](Canvas& c) { f(c, i); }); }; };
  return { K("C01", 0, row([](Canvas& c, int i) { hero(c, i); })), K("C02", 60, row([](Canvas& c, int i) { dadi(c, i); })), K("C03", 120, row([](Canvas& c, int i) { Ex E[3] = {FELIZ, SUSTO, TRISTE}; hero(c, 0, E[i]); })) };
}
}
