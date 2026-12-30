// som.hpp : effects and music. Every time is a frame number of the film.
#pragma once
#include "lok/sound.hpp"
namespace audio {
inline void som(Mesa& M) {
  auto& X = M.X; M.cam = -27; M.ambiente = 4;          // X(sound, frame, dB, left -1 .. right 1); X.amb(sound, from, to, dB) = background
  X.amb(grilos(8.2, 1), 0, 240, -36); X.amb(noite_(8.2, 1), 0, 240, -31);
  anda(X, 0, 90, [](double q) { return 3.2 + q * .036; }, -18, .05);   // same walk formula as p1() in film.hpp, so steps land on the feet
  X(ghanti_(3.6, .7, 1), 100, -20, -.1, -8, 6);
  auto& d = M.musica(30, 0); const char* N[] = {"A2", "D3", "D3", "D2"}; for (int i = 0; i < 13; i++) d.toca("cordas", tanpura, i * .6, N[i % 4], 3, como(1, -16, (i % 3 - 1) * .3, -16));   // drone
  auto& a = M.musica(20, 0); a.mel("sopro", bansuri, .4, "D4:1.4 F#4:.6 A4:1.6", como(1, -16, .2, -7));          // flute
  auto& s = M.musica(20, 165); s.mel("dedo", santoor, 0, "D4:.5 F#4:.5 A4:.5 B4:.5 A4:1.2", como(.9, -14, .15, -10));
}
}
