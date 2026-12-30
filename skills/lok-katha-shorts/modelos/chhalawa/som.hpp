// the sound of Chhalawa. Home and memory are Bhoopali (D E F# A B); the jungle is Bhairav (D Eb F# G A Bb).
#pragma once
#include "lok/sound.hpp"
namespace audio {
inline void efeitos_ch(Efeitos& X) {
  auto v = [](double y0, double q0, double k) { return [=](double q) { return y0 + (q - q0) * k; }; }; auto cor = [&](vector<double> Q, double g) { for (double q : Q) X(coracao(), q, g, 0, -60); };
  // 1: he walks, and something walks a little behind
  X.amb(grilos(2.4, 1), 0, 67, -37, .05); X.amb(noite_(2.4, 1), 0, 67, -31, .05); anda(X, 0, 67, v(2.4, 0, .038), -15, .05); anda(X, 24, 67, v(2.4, 0, .038), -27, -.3, 150, 5.5, -10);
  // 2: last stone, evening turns to night
  X.amb(noite_(3, 2), 65, 153, -34); X(passaro(2, 2500), 69, -29, -.6); X(passaro(5, 2300), 82, -31, .6); X(norm(baque(.35, 85, 2) + .7 * madeira(190, .25, 2) + .3 * pf(branco(.35, 2), 700, 3500).cada([](double t) { return std::exp(-t / .02); })), 88, -11, .15); X(passa(1.1, .65, 160, 900, .9, 2), 97, -19); X.amb(grilos(3.2, 3), 116, 206, -37, .5);
  // 3: coins
  for (int i = 0; i < 3; i++) X(tinido(3000 + 260 * i, .16, i), 154 + i * 4.5, -23, .1); X(moeda(.35, 3150), 171, -19, .1); X(tinido(3500, .14, 8), 173.5, -22, .15); X(papel(.28, 3, 70), 172, -23, .1); X(papel(.25, 4, 60), 191, -26);
  // 4 and 5: the long path, then the wall of trees
  X.amb(grilos(6.6, 4), 204, 420, -36); X.amb(noite_(7.4, 4), 202, 422, -32); anda(X, 204, 267, v(3.2, 204, .036), -20, .1, 190); anda(X, 267, 335, v(5.4, 267, .034), -19, 0, 190); X(passa(2.2, 1.4, 90, 380, 1, 5), 272, -20);
  // 6 and 7: the bell of Devi Maa
  X(ghanti_(3.8, .75, 1), 349, -20, -.1, -8, 6); X(ghanti_(3.8, .6, 2), 386, -24, -.1, -7, 6); anda(X, 335, 393, v(7.45, 335, .036), -20, -.2, 190); X.amb(fogueira(2.6, 6) * .5, 340, 463, -42); X.amb(grilos(1.7, 7), 412, 466, -39); X(papel(.45, 7, 45), 421, -26);
  // 8: into the trees
  X.amb(noite_(2.4, 8, .7), 460, 520, -26); X.amb(grilos(1.9, 8), 462, 518, -36); anda(X, 462, 518, [](double q) { return (q - 462) * .040; }, -21, 0, 185); X(passa(1.6, 1.0, 80, 420, 1, 8), 470, -22);
  // 9: the crickets stop, his foot stops
  X.amb(grilos(1.9, 9), 517, 573, -34, .06); X.amb(noite_(3.4, 9, .6), 517, 616, -29); for (double q : {525.2, 539.1, 553.0, 566.9}) { X(passo(q, 200), q, -14, .1); X(capim(.16, q), q - .6, -23, .1); } X(sopro_(.32, false, 9), 579, -22, .1, -22); X(passa(1.4, 1.0, 100, 500, 1, 9), 578, -27, -.6);
  // 10: the voice
  X.amb(noite_(3.5, 10, .55), 612, 714, -28); cor({628, 654, 680, 704}, -17); X(brilho_({"D5", "A5"}), 646, -30, .1);
  // 11 and 12: the real one, at home
  X.amb(noite_(2, 11, 1.3), 713, 776, -41); for (int i = 0; i < 3; i++) X(passaro(10 + i, 2800 + 250 * i), 716 + i * 19, -25, i % 2 ? .6 : -.5); X(risada(.8, 11, 330, .15), 717, -21, .05); for (int i = 0; i < 8; i++) X(tinido(4300 + 170 * (i % 3), .10, i), 717 + i * 7.5, -31, .15); X.amb(fogueira(1.3, 12), 776, 812, -31); X(tinido(900, .3, 12), 786, -30, -.4); X.amb(noite_(1, 12), 812, 838, -30, .15); X.amb(grilos(.95, 12), 812, 838, -38, .15);
  // 13: he almost turns
  X.amb(noite_(6, 13, .55), 837, 1013, -28); cor({842, 866, 890, 918, 948, 978}, -17); X(papel(.25, 13, 55), 846, -22, -.1); X(papel(.25, 14, 55), 867, -22, .1); X(sopro_(.55, true, 13), 874, -24, 0, -22); X(gemido(.4, 150, 1.2, 13, .5), 884, -30, -.3);
  // 14: this morning
  X.amb(noite_(2.4, 14, 1.3), 1012, 1082, -41); for (int i = 0; i < 3; i++) X(passaro(20 + i, 3000 + 200 * i), 1014 + i * 22, -26, i % 2 ? .6 : -.6); for (int i = 0; i < 4; i++) X(tinido(4300 + 200 * (i % 3), .10, i), 1026 + i * 6, -29, -.1); X(papel(.3, 15, 70), 1048, -22, .1); for (double q : {1063.7, 1071.2, 1078.7}) X(baque(.12, 150, q), q, -22, .1, -40);
  X.amb(noite_(1.3, 15, .55), 1082, 1117, -28, .04); cor({1086, 1104}, -17);
  // 15: 1117 to 1173, nothing at all. One breath
  X(sopro_(.5, true, 15), 1154, -35, 0, -60);
  // 16: the same words, and the mist is closer
  X.amb(noite_(4.7, 16, .6), 1174, 1311, -26, .5); cor({1180, 1202, 1224, 1245, 1265, 1284, 1302}, -17); X(passa(3.6, 3.0, 90, 520, 1, 16), 1200, -22);
  // 17: one ribbon, the same shape each time
  X.amb(noite_(3.1, 17, .55), 1310, 1400, -29); X(passa(.9, .4, 300, 1100, .7, 17), 1308, -23, -.6);
  // 18: by the fire
  X.amb(fogueira(4.5, 18), 1399, 1533, -26); X.amb(grilos(4.5, 18), 1399, 1533, -40); X(baque(.7, 46, 18), 1433, -15, 0, -10); X(papel(.4, 18, 40), 1440, -28, -.2);
  X.amb(noite_(2.8, 19, .7), 1530, 1613, -29); X(passa(1.3, .9, 260, 1500, .7, 19), 1530, -21, -.4); X(passa(1.1, .25, 200, 900, .8, 20), 1575, -20, -.4);
  // 19: he keeps walking
  X.amb(noite_(5.1, 21, .6), 1612, 1765, -27); anda(X, 1612, 1680, [](double q) { return (q - 1612) * .036; }, -15, 0, 195); anda(X, 1680, 1763, v(7.6, 1680, .034), -15, .1, 195); { Sorte r(19); for (int i = 0; i < 15; i++) X(tinido(r.entre(3400, 6200), .12, i), 1682 + i * 5.4 + r.entre(-1.5, 1.5), -29 - r.entre(0, 4), -.25); }
  // 20: out of the trees. The voice stops, the crickets come back
  anda(X, 1763, 1897, v(12.1, 1763, .034), -17, 0, 190); X.amb(noite_(3.4, 22, .6), 1762, 1862, -28, .8); X.amb(grilos(4.4, 22), 1858, 1899, -35, .5); X(sopro_(.7, true, 20), 1868, -30, 0, -22);
  // 21 and 22: what was in the pocket
  X.amb(fogueira(4.6, 23), 1897, 2036, -31); X.amb(fogueira(1.2, 24), 2035, 2070, -33); X(papel(.3, 21, 70), 1932, -20, .05); X(papel(.35, 22, 60), 1955, -22, .05); X(brilho_({"D5", "F#5", "A5", "D6"}), 2042, -19); X.amb(noite_(1.2, 24, 1.3), 2070, 2105, -41); X(ghanti_(3.4, .4, 2), 2072, -28, .2, -7, 6); X(passaro(24, 2900), 2078, -26, -.6); X.amb(fogueira(1.4, 25), 2105, 2145, -31); X(papel(.3, 25, 55), 2110, -23); for (int i = 0; i < 4; i++) X(tinido(4300 + 200 * (i % 3), .10, i), 2110 + i * 7, -30, .1);
  // 23: many paths
  X.amb(grilos(5.5, 26), 2143, 2309, -36); X.amb(noite_(5.6, 26), 2143, 2309, -30); anda(X, 2206, 2236, v(2.6, 2206, .034), -20, .15, 185); anda(X, 2268, 2307, v(3.62, 2268, .034), -20, .15, 185); X(papel(.25, 26, 50), 2240, -27, .15); X(passa(1.3, .8, 100, 480, 1, 26), 2234, -21, -.5);
  // 24: the secret
  X.amb(grilos(4.2, 27), 2306, 2430, -39); X(cochicho(1.85, 27), 2328, -27, -.1, -20); X(risada(.9, 27, 325, .15), 2388, -20, -.15); X(risada(.9, 28, 175, .16), 2391, -20, .2); for (int i = 0; i < 4; i++) X(tinido(4300 + 200 * (i % 3), .10, i), 2389 + i * 8, -30, -.1);
  // 25: another one walks home. In the last second the crickets stop, and there are two sets of steps
  X.amb(grilos(3.5, 28), 2429, 2530, -36, .05); X.amb(noite_(4.2, 28), 2428, 2553, -31, .05); anda(X, 2429, 2553, v(2.4, 2486, .038), -15, .05); anda(X, 2505, 2553, v(2.4, 2486, .038), -25, -.3, 150, 5.5, -10);
}
// ---------------------------------------------------------------- music
inline void som(Mesa& M) {
  efeitos_ch(M.X); M.cam = -27; M.ambiente = 4; M.pancadas = {{0, 4, 1e9}, {613, 5, .8}, {1218, 5, .8}, {2042, 3, .4}};
  // the drone
  auto& d = M.musica(30, 0); const char* C[] = {"A2", "D3", "D3", "D2"}; auto drone = [&](double a, double b, double g, double pas = 17) { int i = 0; for (double q = a; q < b; q += pas, i++) d.toca("cordas", tanpura, d.b(q), C[i % 4], min(4.4, (b + 24 - q) / 30), como(1, g, (i % 3 - 1) * .3, -16)); };
  drone(0, 66, -14); drone(116, 400, -16); drone(462, 575, -16, 20); drone(713, 836, -16); drone(1012, 1078, -16); drone(1399, 1530, -14); drone(1866, 2140, -16); drone(2145, 2425, -15); drone(2429, 2553, -14);
  // the low string under the fear
  auto& b = M.musica(30, 0); auto grave = [&](double q0, double q1, const string& ch, double g, double corte = 700, double tr = 0) { Jeito j = como(1, g - (q0 > 1180 && q0 < 1190 ? 8.5 : 6), 0, -14).at(1.0).so(.9).corte(corte); if (tr) j = j.trem(tr); b.ac("cordas", arco, b.b(q0), ch, (q1 - q0) / 30, j); };
  grave(0, 66, "D2 A2", -15); grave(270, 336, "D2 A2 Eb3", -15); grave(462, 616, "D2 A2", -12); grave(612, 714, "D2 Eb2 A2", -9, 800); grave(837, 1013, "D2 Ab2", -10); grave(1080, 1117, "D2 Eb3", -9, 1200, 9); grave(1186, 1312, "D2 Eb2 A2 Bb2", -8, 1000); grave(1310, 1400, "D2 A2", -11); grave(1530, 1614, "D2 Eb3", -11, 900); grave(1612, 1850, "D2 A2", -11, 900); grave(2478, 2553, "D2 A2", -14);
  // 1: a flute far away
  auto& a = M.musica(20, 0); a.mel("sopro", bansuri, .4, "D4:1.4 Eb4:.5 D4:1.3", como(1, -18, .2, -6));
  // 2 to 4: tired, content
  auto& t = M.musica(20, 67); t.mel("dedo", santoor, 0, "A4:.5 F#4:.5 E4:.5 D4:.9", como(1, -14, .15, -11)); t.mel("dedo", santoor, 4.2, "D4:.5 F#4:.5 A4:1", como(1, -14, .15, -11)); t.mel("sopro", bansuri, 6.8, "A4:1.2! B4:.4 A4:.5 F#4:1.4", como(1, -14, -.1, -8));
  // 5: the trees; 6 and 7: Devi Maa
  auto& e = M.musica(20, 267); e.mel("sopro", bansuri, .5, "D4:1 Eb4:.4 F#4:.5 Eb4:1", como(1, -19, .2, -6)); auto& m = M.musica(20, 335); m.ac("cordas", arco, 0, "D3 A3 F#4", 5.8, como(.8, -18).at(.9).so(.8).corte(1900)); m.mel("dedo", santoor, .7, "D4:.5 A4:.5 D5:1 B4:.5 A4:1 F#4:.5 A4:1.2", como(.9, -17, .15, -9));
  // 11 and 12: the real Patni. Her theme
  auto& p = M.musica(18, 713); p.mel("dedo", santoor, 0, "D5:.5 B4:.5 A4:.5 F#4:.5 A4:.5 B4:.5 A4:.5", como(1, -15, .1, -11)); p.mel("sopro", bansuri, .1, "A4:1! B4:.5 D5:1.4!", como(1, -17, -.1, -8)); p.mel("dedo", santoor, 3.7, "E4:.6 F#4:.6 D4:1", como(.8, -17, .1, -9));
  // 13: held breath
  auto& h = M.musica(22, 837); h.mel("dedo", pizz, .4, "D3:.5 -:.5 Eb3:.5 -:1.5 D3:.5 -:1 A2:.5 -:1 D3:.5", como(.8, -15, .1));
  // 14: her theme again, small
  auto& r = M.musica(18, 1012); r.mel("dedo", santoor, 0, "D5:.5 B4:.5 A4:.5 F#4:.5 A4:.5 B4:.5 A4:.6", como(.9, -16, .1, -10));
  // 17: the same three notes, exactly the same, four times
  auto& f = M.musica(22, 1312); for (int i = 0; i < 4; i++) { Jeito j = como(1, -13, -.45, -4); j.hum = 0; f.mel("sopro", bansuri, i, "F#4:.28 G4:.22 Eb4:.34", j); }
  // 18: a story by the fire
  auto& k = M.musica(22, 1399); k.mel("dedo", santoor, 0, "D4:.5 A3:.5 D4:.5 Eb4:.5 D4:1 A3:.5 Bb3:.5 A3:1 D4:.9", como(.9, -14, .15, -11)); for (int i = 0; i < 6; i++) k.toca("perc", tabla, i, {}, 0, como(i % 2 ? .6 : .9, -18, -.12, -18).sem(i % 2 ? 3 : 2)); k.mel("sopro", bansuri, 6.1, "F#4:.5 G4:.4 Eb4:.8", como(.9, -16, -.3, -5));
  // 19: steady steps, her name for courage
  auto& s_ = M.musica(18, 1612); for (int i = 0; i < 8; i++) { s_.toca("perc", tabla, i, {}, 0, como(.9, -14, -.12, -18).sem(2)); s_.toca("perc", tabla, i + .5, {}, 0, como(.6, -20, .12, -18).sem(3)); } s_.mel("dedo", santoor, 0, "D4:.5 A4:.5 D4:.5 A4:.5 E4:.5 A4:.5 F#4:.5 A4:.5 D4:.5 A4:.5 D4:.5 B4:.5 F#4:.5 A4:.5 A4:.8", como(.8, -16, .2, -12)); for (int i = 0; i < 3; i++) { Jeito j = como(1, -18, -.5, -3); j.hum = 0; s_.mel("sopro", bansuri, 4 + i * 1.35, "F#4:.34 G4:.27 Eb4:.42", j); }
  // 20: home in sight
  auto& o = M.musica(20, 1763); o.ac("cordas", arco, .4, "D3 A3 E4", 3.6, como(.8, -18).at(1).so(.5).corte(1700)); o.ac("cordas", arco, 4.1, "D3 A3 F#4 A4", 2.7, como(1, -16).at(.5).so(.5).corte(2400)); o.mel("sopro", bansuri, 4.3, "A4:.8! B4:.4 A4:1.2", como(1, -13, -.1, -8));
  // 21 and 22: the thread
  auto& g = M.musica(20, 1897); g.mel("dedo", santoor, .3, "D4:1 E4:1 F#4:1 A4:1 B4:1 A4:.9", como(.8, -16, .15, -10)); g.ac("cordas", arco, 3.4, "D3 A3 E4", 3.4, como(.8, -18).at(1.4).so(.2).corte(2000)); g.ac("cordas", arco, 6.95, "D3 A3 F#4 D5", 5.2, como(1, -18).at(.12).so(.8).corte(2700)); g.ac("dedo", santoor, 7.1, "D4 F#4 A4 D5", 2, como(1.1, -14, 0, -9), .1); g.mel("sopro", bansuri, 8.3, "D5:1! B4:.4 A4:.8 B4:.4 A4:1.4!", como(1, -16, -.1, -7));
  // 23: the saying
  auto& w = M.musica(22, 2145); w.mel("sopro", bansuri, .2, "A4:1.2! B4:.4 A4:.4 F#4:1 -:.6 F#4:.6 Eb4:.9 -:.4 D4:1.2", como(1, -13, -.1, -7)); w.ac("cordas", arco, 0, "D3 A3", 7, como(.8, -19).at(.9).so(.8).corte(1500));
  // 24: their secret
  auto& x = M.musica(18, 2307); x.mel("dedo", santoor, 0, "D4:.5 A4:.5 F#4:.5 A4:.5 D4:.5 B4:.5 F#4:.5 A4:.5 D5:.5 B4:.5 A4:.5 F#4:.5 A4:.5 D5:.5", como(.9, -14, .15, -12)); x.ac("cordas", arco, 4.4, "D3 A3 F#4", 2.4, como(.9, -18).at(.3).so(.4).corte(2300));
  // 25: the first notes again, so the end runs into the beginning
  auto& z = M.musica(20, 2486); z.mel("sopro", bansuri, .4, "D4:1.4 Eb4:.5 D4:1.3", como(1, -18, .2, -6)); auto& z0 = M.musica(20, 2429); z0.mel("dedo", santoor, 0, "D4:1 A3:1.2", como(.8, -17, .15, -9));
  for (auto& q : M.M) q->mudo.push_back({1117, 1174});
}
}  // namespace audio
