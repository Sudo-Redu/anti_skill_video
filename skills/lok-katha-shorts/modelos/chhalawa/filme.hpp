// filme.hpp : THE FILM. 25 scenes, 2553 frames (85.1 s), timed to the narration. Clean cuts.
#pragma once
#include "lok/stage.hpp"
namespace filme {
const int NF = 2553;
// ---- 1: something walks behind him
inline double y1(double q, double q0) { return 2.4 + (q - q0) * .038; }
inline void m1(Mundo& m) { lugar_mata(m); luz_anda(m, [](double q) { return na_mata(y1(q, 0)); }); }
inline void nevoas(Quadro& Q, int q, double y, double a) { nevoa(Q, q, na_mata(y + 8), 3.4, 1.9, .42 * a, "#A8E0E0", 2); nevoa(Q, q, na_mata(y + 3.5), 2.4, 1.1, .34 * a, "#A8E0E0", 5); }
inline void c1(Quadro& Q, int q) { double y = y1(q, 0); nevoas(Q, q, 1.6, 1); rl(Q, q, na_mata(y), 2, {}, 0, {.passo = ph(y)}); nevoa(Q, q, na_mata(y - 1.0) + V3{.3, 0, 0}, 1.1, .45, .30, "#A8E0E0", 8); }
// ---- 2: last stone, then the sky turns
inline const V3 P2{.72, 1.62, 0};
inline void pedra2(Mundo& m) { m.contorna(m.caixa({.40, .40, .18}, {1.30, 2.48, 1.06}, mat("#C8B8A4", {.rug = .9, .classe = PEDRA}), {.bis = .03}), 3.4)->vis = [](double q) { return q >= 88; }; }
inline void m2(Mundo& m) { lugar_obra(m); pedra2(m); }
inline void noite2(Quadro& Q, double a) { if (a > 0) Q.pinta([](Canvas& c) { c.drawRect(-10, -10, 1090, 1930, F("#141A52")); Sorte r(5); for (int i = 0; i < 90; i++) { double x = r.entre(0, 1080), y = r.entre(0, 1920), k = r.entre(1.5, 4.5); c.drawPath(el(x, y, k, k), F("#FFF6D8", r.entre(.5, 1))); } }, min(a, 1.)); }
inline void c2(Quadro& Q, int q) { double t = sv(q, 67, 86), s = sv(q, 90, 100); RamuP o; Br a{{{84, -418}, {150, -372}, {214, -420}}, 100, -1, [](Canvas& c, V2 h) { novo::forma(c, pol({{h.x - 34, h.y - 84}, {h.x + 132, h.y - 90}, {h.x + 146, h.y - 8}, {h.x + 134, h.y + 10}, {h.x - 40, h.y + 6}}), {"#E0C8B4", "#B8A090", "#7E6A64"}, 13, 10, 18); }}, b = a, v{{{84, -418}, {120, -338}, {120, -262}}, -6, -1}; b.P = {{84, -418}, {164, -410}, {226, -474}}; Br r = q < 90 ? meio(a, b, t) : meio(b, v, s); if (q >= 88) r.obj = nullptr; o.D = r; rl(Q, q, P2, 1, o, 0, {.luz = false}); noite2(Q, sv(q, 103, 112)); }
inline void m2b(Mundo& m) { lugar_obra(m, true); pedra2(m); m.luz(P2 + V3{.5, -.3, .9}, 9, "#FFB04E", .1); }
inline void c2b(Quadro& Q, int q) { RamuP o; o.e = q < 142 ? novo::SUSTO : novo::CALMO; rl(Q, q, P2, 1, o); noite2(Q, 1 - sv(q, 112, 122)); }
// ---- 3: coins into the pocket
inline const V3 P3{.35, .7, 0};
inline void moedas(Canvas& c, V2 h) { for (int i = 0; i < 3; i++) novo::forma(c, el(h.x + 14 + i * 15, h.y + 14 - (i % 2) * 13, 15, 15), novo::LATAO, 7, 3, 5); }
inline void m3(Mundo& m) { lugar_obra(m, true); m.luz({.05, -.5, 1.0}, 7, "#FFB45A", .1); }
inline void c3(Quadro& Q, int q) { double t = sv(q, 152, 166), d = sv(q, 168, 175), s = sv(q, 190, 202); Br a{{{-86, -422}, {-140, -320}, {-60, -300}}, 80, 1, moedas}, b{{{-86, -422}, {-112, -330}, {30, -424}}, 96, 1, moedas}, e{{{-86, -422}, {-110, -326}, {42, -392}}, 120, 1}; Br r = q < 168 ? meio(a, b, t) : meio(b, e, d); if (q >= 172) r.obj = nullptr; if (q > 178 && q < 192) r.P[2] = r.P[2] + V2{4 * std::sin(q * .9), 0}; if (s > 0) r = meio(e, a, s), r.obj = nullptr; RamuP o; o.e = q < 182 ? novo::CALMO : novo::FELIZ; o.E = r; rl(Q, q, P3, 0, o, 0, {.luz = false}, [=](Canvas& c) { if (q >= 170 && q < 198) bolso_frente(c); }); }
// ---- 4: the long way home
inline V3 p4(double q) { double y = 3.2 + (q - 204) * .036; return {c_trilha(y), y, h_trilha(c_trilha(y), y)}; }
inline void m4(Mundo& m) { lugar_trilha(m); luz_anda(m, p4); }
inline void c4(Quadro& Q, int q) { rl(Q, q, p4(q), 2, {}, 0, {.passo = ph(p4(q).y)}); }
// ---- 5: the path runs into a black wall of trees
inline V3 p5(double q) { double y = -3.6 + (q - 267) * .034; return {c_beira(y), y, .02}; }
inline void m5(Mundo& m) { lugar_beira(m); luz_anda(m, p5); }
inline void c5(Quadro& Q, int q) { sprite(Q, q, {2.0, 8.2, .9}, 1, [](Canvas& c) { Paint z = F("#FFA040", .55); z.borrao = .5; c.drawPath(el(0, 0, 1.2, 1.2), z); }, {-3, 3, -3, 3}, Sp().sombra(0).vol(false).brilho(1.8)); nevoa(Q, q, {-.6, 7.4, 0}, 4.2, 1.3, .30, "#9AC8E0", 3); rl(Q, q, p5(q), 2, {}, 0, {.passo = ph(p5(q).y + 9)}); }
// ---- 6 and 7: Devi Maa
inline void m6(Mundo& m) { lugar_mandir(m); }
inline V3 p6(double q) { double y = -1.55 + min(q - 335, 58.) * .036; return {-.55, y, .02}; }
inline void c6(Quadro& Q, int q) { bool a = q < 393; rl(Q, q, p6(q), a ? 2 : 1, {}, 0, {.passo = a ? ph(p6(q).y + 9) : -1}); }
inline void c7(Quadro& Q, int q) { double b = sv(q, 421, 440) - .55 * sv(q, 452, 462); RamuP o; o.e = novo::FECHADO; o.namaste = true; rl(Q, q, {-.55, .55, .02}, 1, o, 0, {.giro = 9 * b, .luz = false}); }
// ---- 8: into the jungle, the warm light shrinks
inline double y8(double q) { return 8.2 - (q - 462) * .040; }
inline void m8(Mundo& m) { lugar_mata(m); devi_mandir(m, {c_mata(14.6) + .15, 14.6, .05}); luz_anda(m, [](double q) { return na_mata(y8(q)); }, 7, {-.35, -.25, .8}); }
inline void c8(Quadro& Q, int q) { double k = 1 - .62 * sv(q, 462, 518); sprite(Q, q, {c_mata(14) + .15, 13.6, 1.3}, 1, [k](Canvas& c) { Paint z = F("#FFA040", .62 * k); z.borrao = .55; c.drawPath(el(0, 0, 1.6 * k, 1.7 * k), z); }, {-4, 4, -4, 4}, Sp().sombra(0).vol(false).brilho(1.8)); nevoa(Q, q, na_mata(10.5), 2.2, 1.0, .26 + .3 * sv(q, 480, 518), "#A8E0E0", 5); rl(Q, q, na_mata(y8(q)), 0, {}, 0, {.passo = ph(y8(q))}); nevoa(Q, q, na_mata(4), 1.8, .4, .24, "#A8E0E0", 8); }
// ---- 9: the foot that stops in the air
inline double x9(double q) { return .30 - max(0., 574 - q) * .036; }
inline V3 p9(double x) { return {x, y_lado(x), .02}; }
inline void m9(Mundo& m) { lugar_lado(m); luz_anda(m, [](double q) { return p9(x9(q)); }, 7, {.42, -.25, .8}); }
inline void nl(Quadro& Q, int q, double x, double y, double w, double h, double a, int s) { nevoa(Q, q, {x, y, 0}, w, h, a, "#A8E0E0", s); }
inline void c9(Quadro& Q, int q) { double x = x9(q), s = sv(q, 580, 614); nl(Q, q, .5, 3.2, 4.5, .9, .30, 2); nl(Q, q, -2.6 + .9 * s, .5, 1.5, 1.5, .75 * s, 6); RamuP o; o.e = q < 578 ? novo::CALMO : novo::SUSTO; rl(Q, q, p9(x), 1, o, 0, {.passo = ph(x - .30) + PI / 2 + 20 * PI, .alto = 34 + 46 * sv(q, 568, 576)}); nl(Q, q, .8, -.9, 2.6, .35, .22, 8); }
// ---- 10 and 16: the voice
inline const double Y10 = 4.0;
inline void m10(Mundo& m) { lugar_mata(m); m.luz(na_mata(Y10) + V3{-.4, -.35, .8}, 7, "#FFB04E", .1); }
inline void c10(Quadro& Q, int q) { double b = .85 * sv(q, 640, 676); nevoa(Q, q, na_mata(12), 3.4, 1.9, .42, "#A8E0E0", 2); nevoa(Q, q, na_mata(8.5), 1.5, 1.5 + .2 * sv(q, 611, 700), .40 + .25 * sv(q, 611, 640), "#B8F0EC", 5); RamuP o; o.e = novo::SUSTO; rl(Q, q, na_mata(Y10) + V3{.004 * std::sin(q * 1.9) * sv(q, 612, 620), 0, 0}, 0, o, b); }
inline void c16(Quadro& Q, int q) { double s = sv(q, 1173, 1300); nevoa(Q, q, na_mata(12), 3.4, 1.9, .42, "#A8E0E0", 2); nevoa(Q, q, na_mata(6.6 - 1.3 * s), 1.6, 2.1 + .5 * s, .55 + .3 * s, "#C0F6F0", 5); nevoa(Q, q, na_mata(4.5) + V3{.55, 0, 0}, .55, 1.5, .55 * s, "#C0F6F0", 9); nevoa(Q, q, na_mata(4.4) + V3{-.6, 0, 0}, .5, 1.3, .45 * s, "#C0F6F0", 4); RamuP o; o.e = novo::SUSTO; rl(Q, q, na_mata(Y10) + V3{.004 * std::sin(q * 1.9), 0, 0}, 0, o, .9 + .1 * std::sin(q * .2)); }
// ---- 11 and 12: the real Patni
inline void m11(Mundo& m) { lugar_casa(m, true); }
inline void c11(Quadro& Q, int q) { double w = 26 * std::sin(q * .42), j = .03 * std::fabs(std::sin(q * .30)); an(Q, q, {-.55, 3.0, .40 + j}, KP, 3, [w](Canvas& c) { novo::patni(c, 0, novo::FELIZ, {}, Br{{{80, -426}, {178, -458}, {222 + w, -574}}, 174 - w * .5, 1, nullptr, true}); }); memoria(Q); }
inline void m12(Mundo& m) { lugar_dentro(m); }
inline void c12(Quadro& Q, int q) { bool v = q > 796; an(Q, q, {-.42, 1.05, 0}, KP, 3, [v](Canvas& c) { novo::patni(c, v ? 1 : 0, novo::CALMO); }); }
inline void m12b(Mundo& m) { lugar_casa(m); }
// ---- 13: he almost turns
inline double vira(double q, double q0, double n = 8) { double u = (q - q0) / n; return u < 0 || u > 1 ? 1 : .45 + .55 * std::fabs(2 * u - 1); }
inline void c13(Quadro& Q, int q) { bool lado = q >= 850 && q < 871; double g = 3.5 * sv(q, 838, 850) * (1 - sv(q, 868, 878)); RamuP o; o.e = q < 872 ? novo::SUSTO : fala(q, 892, 940) ? novo::SUSTO : novo::CALMO; nevoa(Q, q, na_mata(11), 3.2, 1.8, .42, "#A8E0E0", 2); nevoa(Q, q, na_mata(7), 1.6, 1.3, .48, "#B8F0EC", 5); rl(Q, q, na_mata(Y10), lado ? 1 : 0, o, .9, {.giro = -g * (lado ? -1 : 1), .sx = min(vira(q, 846), vira(q, 867)), .esp = lado ? -1 : 1}); nevoa(Q, q, na_mata(3.2), 1.8, .4, .24, "#A8E0E0", 8); }
inline void m13b(Mundo& m) { lugar_lado(m); m.luz(p9(.3) + V3{.42, -.35, .8}, 7, "#FFB04E", .1); }
inline void c13b(Quadro& Q, int q) { nl(Q, q, .5, 3.2, 4.5, .9, .30, 2); nl(Q, q, -1.5, .6, 1.3, 1.6, .62, 6); RamuP o; o.e = fala(q, 946, 984) || fala(q, 989, 1010) ? novo::SUSTO : novo::CALMO; rl(Q, q, p9(.3), 1, o, .9); }
// ---- 14: this morning
inline void m14(Mundo& m) { lugar_casa(m, true); }
inline void c14(Quadro& Q, int q) { double t = sv(q, 1024, 1046), d = sv(q, 1048, 1056), f = sv(q, 1060, 1067); an(Q, q, {-.24, 1.6, .02}, KR * .001 + KR, 5, [q](Canvas& c) { c.scale(-1, 1); RamuP o; o.e = q < 1058 ? novo::CALMO : novo::FELIZ; novo::ramu(c, 1, o); });
  Br a{{{88, -420}, {128, -346}, {150, -300}}, 60, -1}, b{{{88, -420}, {160, -372}, {268, -424}}, 104, -1}, e{{{88, -420}, {160, -360}, {272, -392}}, 118, -1}; Br r = t < 1 ? meio(a, b, t) : meio(b, e, d); if (f > 0) { r.P[2] = V2{262 - 13 * std::fabs(std::sin((q - 1060) * .42)), -386}; r.ang = 96; r.aberta = false; }
  sprite(Q, q, {-1.02, 1.55, .02}, 1, [=](Canvas& c) { c.scale(KP); c.rotate(.5 * std::sin(q * .06)); novo::PISCA = q % 79 < 4; novo::patni(c, 1, novo::FELIZ, {}, r); novo::PISCA = 0; }, {-1, 1.1, -1.8, .3}); memoria(Q); }
inline void c14b(Quadro& Q, int q) { double t = sv(q, 1080, 1092); Br a{{{86, -422}, {140, -330}, {120, -290}}, 40, -1}, b{{{86, -422}, {158, -330}, {92, -366}}, -96, -1}; RamuP o; o.e = novo::CALMO; o.D = meio(a, b, t); nevoa(Q, q, na_mata(8), 1.8, 1.4, .45, "#B8F0EC", 5); rl(Q, q, na_mata(Y10), 0, o, 1); }
// ---- 15: silence
inline void c15(Quadro& Q, int q) { nevoa(Q, 1117, na_mata(12), 3.4, 1.9, .42, "#A8E0E0", 2); nevoa(Q, 1117, na_mata(6.6), 2.0, 1.4, .50, "#B8F0EC", 5); RamuP o; o.e = novo::SUSTO; rl(Q, q, na_mata(Y10), 0, o, .9, {.para = true}); Sorte r(12); for (int i = 0; i < 34; i++) { double y = r.entre(1.4, 5), x = c_mata(y) + r.entre(-1.1, 1.1), z = r.entre(.5, 2.7), a = r.entre(0, 180), k = r.entre(.055, .085); if (std::fabs(x - c_mata(y)) < .35 && y < Y10) continue; sprite(Q, 1117, {x, y, z}, 1, [=](Canvas& c) { c.rotate(a); novo::forma(c, cur({{-k, 0}, {0, -k * .42}, {k, 0}, {0, k * .42}}, true), {"#F0D878", "#C8A040", "#7A6A30"}, .013, .005, .008); }, {-.13, .13, -.13, .13}, Sp().sombra(0).brilho(1.3)); } }
// ---- 17: not one word more
inline void c17(Quadro& Q, int q) { double s = sv(q, 1306, 1330); nl(Q, q, .5, 3.2, 4.5, .9, .30, 2); nl(Q, q, -2.2, .5, 1.3, 1.9, .80, 6); fita(Q, q, {-1.75, .15, 1.18}, 1.85, .19, .46, (q - 1310) * .016, 1, "#A8FFF0", 1, s); fita(Q, q, {-1.75, .20, .74}, 1.85, .19, .46, (q - 1310) * .016, sv(q, 1345, 1356)); RamuP o; rl(Q, q, p9(.62), 1, o, .9); }
inline void m17(Mundo& m) { lugar_lado(m); m.luz(p9(.62) + V3{.42, -.35, .8}, 7, "#FFB04E", .1); m.luz({-1.2, -.2, 1.2}, 3, "#90FFF0", .3); }
// ---- 18: what the old people say
inline void m18(Mundo& m) { lugar_casa(m); fogo(m, {.05, -.95, 0}, 1.0, 30); }
inline void c18(Quadro& Q, int q) { bool f = fala(q, 1399, 1530); an(Q, q, {-.92, -.30, 0}, .0020, 9, [f](Canvas& c) { novo::avo(c, 1, f ? novo::SUSTO : novo::CALMO); }); an(Q, q, {1.05, -.30, 0}, .0021, 3, [](Canvas& c) { c.scale(-1, 1); aldeao_p(c, 1, novo::CALMO); }); an(Q, q, {-.22, .20, 0}, .00165, 7, [q](Canvas& c) { novo::menina(c, 0, false, q > 1433 ? novo::SUSTO : novo::CALMO); }); an(Q, q, {.42, .22, 0}, .00160, 5, [q](Canvas& c) { aldeao(c, 0, q > 1440 ? novo::SUSTO : novo::CALMO); });
  sprite(Q, q, {.05, -.9, .6}, 1, [q](Canvas& c) { for (int i = 0; i < 9; i++) { double u = std::fmod(q * .012 + i / 9., 1.); Paint z = F("#C8C0E0", .20 * std::sin(u * PI)); z.borrao = .09; c.drawPath(el(.18 * std::sin(u * 5 + i), -2.4 * u, .10 + .28 * u, .12 + .20 * u), z); } for (int i = 0; i < 16; i++) { double u = std::fmod(q * .020 + i * .381, 1.); c.drawPath(el(.35 * std::sin(i * 2.3 + u * 4), -1.9 * u, .010, .010), F("#FFC050", 1 - u)); } }, {-1.1, 1.1, -3.2, .3}, Sp().sombra(0).vol(false)); rotulo(Q, q, 1408, 1500, "Lok katha"); }
/// a hand made of mist; ab = how far it opens
inline void mao_nevoa(Quadro& Q, int q, V3 p, double ab, double a) { sprite(Q, q, p, 1, [=](Canvas& c) { c.rotate(3 * std::sin(q * .06)); auto tr = [&](const Linha& P, double w) { Paint g = S(w * 1.9, "#A8E8E8", .22 * a); g.borrao = .05; c.drawPath(cur(P), g); Paint z = S(w, "#D8FFFA", .58 * a); z.borrao = .014; c.drawPath(cur(P), z); }; tr({{-1.1, .75}, {-.6, .45}, {-.12, .08}}, .20); tr({{-.12, .08}, {.02, -.05}}, .30); for (int i = 0; i < 5; i++) { double g = -1.75 + i * .42, f = (1 - ab) * 1.7, L = i == 0 ? .26 : .34; V2 b{.02 + .11 * std::cos(g), -.05 + .12 * std::sin(g)}, m{b.x + L * .55 * std::cos(g), b.y + L * .55 * std::sin(g)}, e{m.x + L * .55 * std::cos(g + f), m.y + L * .55 * std::sin(g + f)}; tr({b, m, e}, .075); } }, {-1.5, .9, -1, 1.2}, Sp().sombra(0).vol(false).brilho(1.1)); }
inline void m18b(Mundo& m) { lugar_casa(m); m.luz({-1.7, 2.0, 1.6}, 5, "#90FFF0", .3); }
inline void c18b(Quadro& Q, int q) { bool f = q < 1572 && (q / 5) % 2; an(Q, q, {-.30, 2.9, .40}, KP, 3, [f](Canvas& c) { novo::patni(c, 0, f ? novo::FELIZ : novo::CALMO); }); double s = sv(q, 1530, 1546), g = sv(q, 1576, 1590); nl(Q, q, -2.0, 2.6, .9, 1.0, .40, 6); fita(Q, q, {-.52, 2.55, 1.62}, 1.05, .15, .42, -(q - 1530) * .022, (1 - g), "#FFE0A0", -1, s, -.42); mao_nevoa(Q, q, {-1.55, 2.4, 1.12}, .25 + .75 * g, 1); memoria(Q, "#C8E8F0"); }
// ---- 19: he keeps walking
inline double y19(double q) { return 9.4 - (q - 1612) * .036; }
inline void m19(Mundo& m) { lugar_mata(m); luz_anda(m, [](double q) { return na_mata(y19(q)); }, 7, {-.35, -.25, .8}); }
inline void c19(Quadro& Q, int q) { double y = y19(q); nevoa(Q, q, na_mata(y + 5), 3.0, 1.8, .45, "#A8E0E0", 2); nevoa(Q, q, na_mata(y + 1.9), 1.5, 1.5, .55, "#B8F0EC", 5); for (int s : {-1, 1}) fita(Q, q, na_mata(y + 1.2) + V3{s * 1.35, 0, 1.45}, 1.0, .12, .40, (q - 1612) * .016, .8, "#A8FFF0", -s, 1, -.10); RamuP o; o.e = (q / 7) % 2 ? novo::FECHADO : novo::CALMO; if (q % 42 < 18) o.e = (q / 5) % 2 ? novo::SUSTO : novo::CALMO; rl(Q, q, na_mata(y), 0, o, .95, {.passo = ph(y)}); nevoa(Q, q, na_mata(y - 1.1), 1.8, .35, .22, "#A8E0E0", 8); }
inline double x19(double q) { return -1.4 + (q - 1680) * .034; }
inline void m19b(Mundo& m) { lugar_lado(m); luz_anda(m, [](double q) { return p9(x19(q)); }, 7, {.42, -.25, .8}); }
inline void c19b(Quadro& Q, int q) { double x = x19(q); nl(Q, q, 0, 3.2, 4.5, .9, .30, 2); nl(Q, q, x - 1.9, .5, 1.1, 1.8, .72, 6); V3 p = p9(x); fita(Q, q, {x - 1.75, p.y + .15, 1.00}, 1.30, .17, .42, (q - 1680) * .018, 1); estilhaco(Q, q, p + V3{.12, .12, .90}, 1); RamuP o; o.e = (q / 6) % 3 == 0 ? novo::SUSTO : novo::CALMO; rl(Q, q, p, 1, o, 1, {.passo = ph(x + 9)}); }
// ---- 20: out of the trees
inline V3 p20(double q) { double y = -7.9 + (q - 1763) * .034; return {c_casa(y), y, .02}; }
inline void m20(Mundo& m) { lugar_saida(m); luz_anda(m, p20); }
inline void c20(Quadro& Q, int q) { double a = 1 - sv(q, 1846, 1866); rl(Q, q, p20(q), 2, {}, 0, {.passo = ph(p20(q).y + 20)}); double y = min(p20(q).y - 1.1, -6.2); nevoa(Q, q, {c_casa(-6) - .5, y, 0}, 1.7, .95, .62 * (.55 + .45 * a), "#A8E0E0", 5); nevoa(Q, q, {c_casa(-6) + .9, y - .1, 0}, 1.2, .8, .52 * (.55 + .45 * a), "#A8E0E0", 9); fita(Q, q, {c_casa(-6) - 1.0, y + .1, .72}, 1.0, .11, .38, (q - 1763) * .016, .85 * a); }
// ---- 21 and 22: what was in the pocket
inline const V3 R21{-.35, 1.05, 0}, W21{.66, 1.14, 0};
inline const Br FORA{{{86, -422}, {158, -326}, {222, -408}}, 22, -1, nullptr, true};
inline void m21(Mundo& m) { lugar_dentro(m); m.luz({.2, -.5, 1.3}, 5, "#FFC890", .2); }
inline void esposa(Quadro& Q, int q, novo::Ex e, std::optional<Br> D = {}, double dx = 0) { an(Q, q, W21 + V3{dx, 0, 0}, KP, 3, [=](Canvas& c) { c.scale(-1, 1); novo::patni(c, 1, e, {}, D); }); }
inline void c21(Quadro& Q, int q) { double t = sv(q, 1916, 1932), d = sv(q, 1932, 1940), s = sv(q, 1954, 1982); esposa(Q, q, q < 1970 ? novo::CALMO : novo::FELIZ); Br a = novo::solto(1, 86, -422, 46, 170), b{{{86, -422}, {166, -350}, {66, -424}}, -100, -1}, e{{{86, -422}, {160, -334}, {56, -392}}, -120, -1}, f = FORA; a.lado = -1; f.aberta = false; f.ang = 60; Br r = t < 1 ? meio(a, b, t) : s > 0 ? meio(e, f, s) : meio(b, e, d); r.aberta = false; r.lado = -1; RamuP o; o.e = q < 1975 ? novo::CALMO : novo::FELIZ; o.D = r; rl(Q, q, R21, 0, o, .8 * (1 - s), {.luz = false}, [=](Canvas& c) { if (q >= 1933 && s < .25) bolso_frente(c); });
  if (s > 0) sprite(Q, q, R21, 1, [=](Canvas& c) { c.scale(KR * .93, KR); Paint z = F("#FFC04A", .55 * s); z.borrao = 26; c.drawPath(el(r.P[2].x + 14, r.P[2].y - 18, 60, 60), z); }, {-.9, .9, -1.8, .3}, Sp().frente(.05).sombra(0).vol(false).brilho(1.8)); }
inline void c22(Quadro& Q, int q) { double k = sv(q, 2038, 2050); esposa(Q, q, novo::FELIZ); RamuP o; o.e = novo::FELIZ; Br f = FORA; f.aberta = k > .3; f.ang = 60 - 38 * k; o.D = f; rl(Q, q, R21, 0, o, 0, {.luz = false}, [=](Canvas& c) { if (k > .3) { c.save(); c.scale(.93, 1); novo::dhaaga(c, {240, -428}, .55 + .40 * min(1., salta(q - 2043, .5, .3, .5))); c.restore(); } });
  sprite(Q, q, R21, 1, [=](Canvas& c) { c.scale(KR * .93, KR); Paint z = F("#FFC04A", .16); z.borrao = 40; c.drawPath(el(240, -424, 90, 86), z); }, {-.9, .9, -1.8, .3}, Sp().frente(-.05).sombra(0).vol(false).brilho(1.8)); if (q >= 2048) { Visto v = Q.proj(q, R21 + V3{.50, 0, .95}); double t = q - 2048; Q.estrela(v.p.x, v.p.y, 190 * std::sin(min(1., t / 14) * PI), "#FFF3C8", 1, t * 4); } }
inline void m22b(Mundo& m) { lugar_mandir(m, true); }
inline void c22b(Quadro& Q, int q) { double t = sv(q, 2072, 2088); Br a{{{88, -420}, {164, -392}, {236, -450}}, 60, -1, nullptr, true}, b{{{88, -420}, {136, -340}, {150, -416}}, 24, -1, nullptr, true}; Br r = meio(a, b, t); r.aberta = true; an(Q, q, {-.10, .62, .02}, KP, 3, [=](Canvas& c) { novo::patni(c, 1, novo::FELIZ, {}, r); novo::dhaaga(c, r.P[2] + V2{18, -20}, .8); }); memoria(Q); }
inline void c22c(Quadro& Q, int q) { double t = sv(q, 2105, 2116); RamuP o; o.e = novo::FELIZ; Br f = FORA; f.aberta = false; f.ang = 60; f.P[2] = {212, -372}; o.D = f; rl(Q, q, R21, 0, o, 0, {.luz = false}, [=](Canvas& c) { c.save(); c.scale(.93, 1); V2 w = f.P[1] + (f.P[2] - f.P[1]) * .72; novo::risco(c, {{w.x - 20, w.y - 18}, {w.x + 18, w.y + 20}}, 22); novo::risco(c, {{w.x - 18, w.y - 16}, {w.x + 16, w.y + 18}}, 13, "#E0202E"); novo::risco(c, {{w.x - 14, w.y - 12}, {w.x + 12, w.y + 14}}, 4, "#FFD24A"); novo::risco(c, {{w.x + 14, w.y + 16}, {w.x + 10, w.y + 52}}, 11); novo::risco(c, {{w.x + 14, w.y + 16}, {w.x + 10, w.y + 52}}, 5, "#FFD24A"); c.restore(); }); double y = 6 * std::sin(q * .5) * t; Br h{{{88, -420}, {176, -336}, {282, -368 + y}}, 92, -1}; esposa(Q, q, novo::FELIZ, h); }
// ---- 23: many paths, many lights
struct Via { int i; double y, v; };
inline const vector<Via> VIAS{{0, -5.6, .030}, {0, 9, .030}, {0, 24, .03}, {1, 1, .032}, {1, 15, .028}, {1, 31, .03}, {2, 3, .03}, {2, 18, .033}, {2, 34, .03}, {3, 12, .03}, {3, 27, .03}, {4, 13, .03}, {4, 26, .03}};
inline V3 p23(const Via& a, double q) { double y = a.y + (q - 2145) * a.v; return {c_vale(a.i, y), y, h_vale(c_vale(a.i, y), y) + .03}; }
inline void m23(Mundo& m) { lugar_vale(m); luz_anda(m, [](double q) { return p23(VIAS[0], q); }, 9); }
inline void viajante(Quadro& Q, int q, V3 p, int quem, int v, Mov M) { Br l = v == 1 ? com_lalten(1) : com_lalten(0); auto T = [=](Canvas& c) { c.scale(.0021 * M.esp * M.sx, .0021); c.rotate(M.giro); if (M.passo >= 0) { c.translate(0, -9 * std::fabs(std::sin(M.passo))); c.rotate(2 * std::sin(M.passo)); } }; gente::poe(Q, q, p, [=](Canvas& c) { T(c); novo::PASSO = M.passo; if (quem == 0) aldeao(c, v, novo::CALMO, l); else if (quem == 1) aldeao_p(c, v, novo::CALMO, l); else novo::mulher(c, novo::G_mulher1(), novo::S_mulher1(), v, {}, l); novo::PASSO = -1; }, 1, {}, .95); sprite(Q, q, p, 1, [=](Canvas& c) { T(c); c.translate(l.P[2].x, l.P[2].y + 69); Paint z = F("#FFB040", .5); z.borrao = 46; c.drawPath(el(0, 0, 92, 100), z); Paint y = F("#FFF0B0", .9); y.borrao = 9; c.drawPath(el(0, 0, 21, 28), y); }, {-1.1, 1.1, -1.9, .4}, Sp().frente(.05).sombra(0).vol(false).brilho(2)); }
inline void c23(Quadro& Q, int q) { vector<Via> L = VIAS; std::sort(L.begin(), L.end(), [](const Via& a, const Via& b) { return a.y > b.y; }); int n = 0; for (auto& a : L) { V3 p = p23(a, q); viajante(Q, q, p, n++ % 3, 2, {.passo = ph(p.y + 20)}); if (a.y > 0) sprite(Q, q, p + V3{.3, 0, .8}, 1, [](Canvas& c) { Paint z = F("#FFB040", .7); z.borrao = .30; c.drawPath(el(0, 0, .42, .42), z); }, {-1.4, 1.4, -1.4, 1.4}, Sp().frente(.1).sombra(0).vol(false).brilho(2)); } }
inline double y23(double q) { return 2.6 + .034 * (min(q, 2236.) - 2206 + max(0., q - 2268)); }
inline V3 p23b(double q) { double y = y23(q); return {c_trilha(y), y, h_trilha(c_trilha(y), y)}; }
inline void m23b(Mundo& m) { lugar_trilha(m); luz_anda(m, p23b); }
inline void c23b(Quadro& Q, int q) { bool p = q >= 2236 && q < 2268; double g = sv(q, 2240, 2248) * (1 - sv(q, 2258, 2266)); viajante(Q, q, p23b(q), 1, 2, {.passo = p ? -1 : ph(p23b(q).y), .giro = -5 * g, .sx = 1 - .24 * g}); }
// ---- 24: the secret question
inline void m24(Mundo& m) { lugar_casa(m); m.luz({-.4, 1.6, 1.7}, 7, "#FFC890", .2); }
inline void c24(Quadro& Q, int q) { double i = sv(q, 2310, 2326) * (1 - sv(q, 2384, 2394)), r = q >= 2388 ? std::fabs(std::sin((q - 2388) * .34)) : 0; an(Q, q, {-.18, 2.95, .40 + .03 * r}, KR, 5, [=](Canvas& c) { RamuP o; o.e = q >= 2352 && q < 2386 ? novo::SUSTO : q < 2330 ? novo::CALMO : novo::FELIZ; c.rotate(-3 * i); novo::ramu(c, 0, o); }); an(Q, q, {-.86 + .10 * i, 2.85, .40 + .03 * (q >= 2388 ? std::fabs(std::sin((q - 2388) * .34 + 1)) : 0)}, KP, 3, [=](Canvas& c) { c.rotate(6 * i); Br h{{{88, -420}, {140, -440}, {128, -540}}, 176, -1, nullptr, true}, s{{{88, -420}, {118, -350}, {120, -280}}, -6, -1}; Br b = meio(s, h, i); b.aberta = i > .5; novo::patni(c, 1, q >= 2386 || (i > .8 && (q / 5) % 2) ? novo::FELIZ : novo::CALMO, {}, b); }); }
// ---- 25: another one walks home. Same picture as scene 1
inline void m25(Mundo& m) { lugar_mata(m); luz_anda(m, [](double q) { return na_mata(y1(q, 2486)); }); }
inline double Y25(double q) { return y1(q, 2486); }
inline void c25(Quadro& Q, int q) { double y = Y25(q); nevoas(Q, q, 1.6, 1); viajante(Q, q, na_mata(y), 0, 2, {.passo = ph(y)}); nevoa(Q, q, na_mata(y - 1.0) + V3{.3, 0, 0}, 1.1, .45 + .9 * sv(q, 2532, 2553), .30 + .4 * sv(q, 2532, 2553), "#A8E0E0", 8); }
// ================================================================ cut list
inline vector<Clipe> cenas() {
  Tons por{.csombra = "#4A2468", .esc = "#7A4498", .luz = "#FFC070", .ar = {"#F09A90", 14, 110, .60}, .florada = .30, .vinheta = .28}, nt{.csombra = "#1E1A50", .esc = "#3A3A90", .luz = "#FFC878", .ar = {"#4A62B8", 12, 120, .62}, .florada = .40, .vinheta = .32, .amb = {.70f, .72f, .95f}}, mt{.csombra = "#0E2A40", .esc = "#1E4A62", .luz = "#FFC878", .ar = {"#4E9AA0", 5, 26, .72}, .florada = .40, .vinheta = .42, .amb = {.62f, .80f, .84f}}, dn{.csombra = "#4A1E3A", .esc = "#7A3A50", .luz = "#FFD08A", .florada = .34, .vinheta = .34, .amb = {1.f, .90f, .84f}}, di{.csombra = "#6A3E5E", .esc = "#8A5A98", .luz = "#FFE2AE", .ar = {"#F8E0C8", 20, 160, .45}, .florada = .34, .vinheta = .12};
  Tons bei = nt; bei.ar = {"#2A4A80", 10, 90, .45};
  struct E { V3 s = {}; double ab = 5; function<V3(double)> segue = nullptr; }; typedef function<void(Mundo&)> W; typedef function<void(Quadro&, int)> C;
  auto K = [](string nome, int a, int b, vector<Chave> cam, V3 sol, Tons t, W w, C c, double f0, double f1, double ab = 5, function<V3(double)> seg = nullptr) { return Clipe{.nome = nome, .q0 = a, .q1 = b, .cam = std::move(cam), .sol = sol, .tons = t, .segue = seg, .fo = {{a, f0}, {b, f1}}, .ab = [ab](double) { return ab; }, .mundo = w, .cena = c}; };
  auto mata = [](double y) { return c_mata(y); }; auto seg1 = [](double q0) { return [q0](double q) { double y = y1(q, q0); return V3{c_mata(y), y, 0}; }; }; double c4_ = mata(Y10); const V3 LD{.55, .50, -.62}; C nada = [](Quadro&, int) {};
  return {
    K("S01", 0, 67, {{0, {.22, -2.5, 1.20}, {.06, 1.2, 1.10}, 1250}, {67, {-.12, -2.2, 1.12}, {-.02, 1.2, 1.10}, 1250}}, L_LUA2, mt, m1, c1, 2.4, 2.4, 5, seg1(0)),
    K("S02", 67, 112, {{67, {1.0, -2.3, 1.25}, {.98, 1.6, 1.05}, 1750}, {92, {.95, -2.1, 1.25}, {.95, 1.6, 1.15}, 1750}, {112, {.8, -1.9, 1.25}, {.8, 1.6, 4.4}, 1500}}, L_POR, por, m2, c2, 3.8, 3.8),
    K("S02b", 112, 151, {{112, {.8, -1.9, 1.25}, {.8, 1.6, 4.4}, 1500}, {130, {.9, -2.2, 1.25}, {.85, 1.6, 1.20}, 1700}, {151, {.95, -2.1, 1.25}, {.85, 1.6, 1.12}, 1800}}, L_LUA2, nt, m2b, c2b, 3.8, 3.7),
    K("S03", 151, 204, {{151, {.45, -1.5, 1.05}, {.37, .7, .96}, 3000}, {204, {.40, -1.5, 1.02}, {.37, .7, .93}, 3500}}, L_LUA2, nt, m3, c3, 2.2, 2.2),
    K("S04", 204, 267, {{204, {.55, -3.6, 1.7}, {-.65, 6, 1.85}, 1000}, {267, {.15, -2.6, 2.7}, {-.65, 6, 1.75}, 1000}}, L_LUA2, nt, m4, c4, 7, 8),
    K("S05", 267, 335, {{267, {-.35, -9.4, 1.9}, {.55, 6, 2.4}, 1050}, {335, {.0, -6.0, 1.45}, {.55, 7, 2.5}, 1050}}, L_LUA2, bei, m5, c5, 8, 8),
    K("S06", 335, 419, {{335, {-.55, -5.4, 1.35}, {.45, 2.2, 1.85}, 1100}, {419, {.15, -3.1, 1.15}, {.85, 2.2, 1.55}, 1250}}, L_LUA2, nt, m6, c6, 7, 5),
    K("S07", 419, 462, {{419, {-1.0, -2.3, 1.10}, {-.18, 1.0, 1.10}, 2150}, {462, {-.85, -2.1, 1.08}, {-.14, 1.0, 1.08}, 2400}}, L_LUA2, nt, m6, c7, 2.9, 2.7),
    K("S08", 462, 518, {{462, {mata(4) + .3, 3.6, 1.05}, {mata(9), 9, 1.35}, 1450}, {518, {mata(2) + .1, 1.7, 1.15}, {mata(8), 8.5, 1.25}, 1450}}, L_LUA2, mt, m8, c8, 4.6, 4.3),
    K("S09", 518, 614, {{518, {.45, -4.0, 1.05}, {.10, 0, 1.0}, 1700}, {574, {.25, -3.8, 1.0}, {.0, 0, .98}, 1750}, {614, {.20, -3.2, .92}, {-.10, 0, .93}, 1800}}, L_LUA2, mt, m9, c9, 4, 3.2, 5, [](double q) { return V3{x9(q), 0, 0}; }),
    K("S10", 614, 713, {{614, {c4_ + .12, 1.75, 1.10}, {c4_, 4, 1.10}, 2450}, {713, {c4_ + .02, 1.95, 1.06}, {c4_, 4, 1.06}, 2550}}, L_LUA2, mt, m10, c10, 2.25, 2.05, 7),
    K("S11", 713, 776, {{713, {-.10, -1.7, 1.45}, {-.42, 3, 1.35}, 2700}, {776, {-.35, -1.1, 1.40}, {-.48, 3, 1.35}, 2900}}, L_DIA, di, m11, c11, 4.7, 4.1),
    K("S12", 776, 812, {{776, {.35, -2.4, 1.25}, {-.10, 1.2, 1.08}, 1900}, {812, {.15, -2.2, 1.25}, {-.05, 1.2, 1.08}, 1900}}, LD, dn, m12, c12, 3.5, 3.3),
    K("S12b", 812, 837, {{812, {-.5, -2.0, 1.6}, {-.2, 4, 1.9}, 1200}, {837, {-1.2, -13.5, 6.2}, {-.2, 4, 2.0}, 1200}}, L_LUA2, nt, m12b, nada, 6, 18),
    K("S13", 837, 946, {{837, {c4_ + .10, .9, 1.10}, {c4_, 4, 1.02}, 2300}, {946, {c4_ - .10, 1.35, 1.08}, {c4_, 4, 1.02}, 2300}}, L_LUA2, mt, m10, c13, 3.1, 2.65),
    K("S13b", 946, 1012, {{946, {.55, -2.7, 1.10}, {.16, 0, 1.08}, 2300}, {1012, {.42, -2.3, 1.10}, {.22, 0, 1.08}, 2300}}, L_LUA2, mt, m13b, c13b, 2.7, 2.3),
    K("S14", 1012, 1082, {{1012, {-.80, -1.4, 1.10}, {-.70, 1.6, 1.00}, 2100}, {1082, {-.45, -1.1, 1.05}, {-.55, 1.6, .95}, 2600}}, L_DIA, di, m14, c14, 2.9, 2.7),
    K("S14b", 1082, 1117, {{1082, {c4_ + .10, 1.9, 1.02}, {c4_ + .06, 4, .96}, 3000}, {1117, {c4_ + .06, 2.0, 1.00}, {c4_ + .06, 4, .93}, 3400}}, L_LUA2, mt, m10, c14b, 2.1, 2.0),
    K("S15", 1117, 1173, {{1117, {c4_ + .1, -.6, 1.20}, {c4_, 4, 1.40}, 1500}, {1173, {c4_ + .1, .0, 1.18}, {c4_, 4, 1.32}, 1500}}, L_LUA2, mt, m10, c15, 4.6, 4),
    K("S16", 1173, 1310, {{1173, {c4_ + .12, 1.75, 1.10}, {c4_, 4, 1.10}, 2450}, {1310, {c4_ + .02, 1.98, 1.06}, {c4_, 4, 1.06}, 2600}}, L_LUA2, mt, m10, c16, 2.25, 2.02, 7),
    K("S17", 1310, 1399, {{1310, {-.60, -4.4, 1.10}, {-.18, 0, 1.08}, 1750}, {1399, {.05, -4.1, 1.10}, {-.06, 0, 1.08}, 1750}}, L_LUA2, mt, m17, c17, 4.2, 3.9),
    K("S18", 1399, 1530, {{1399, {.35, -5.4, 1.55}, {.05, -.3, 1.25}, 1700}, {1530, {-.20, -4.5, 1.30}, {.02, -.3, 1.10}, 1700}}, L_LUA2, nt, m18, c18, 5.0, 4.2),
    K("S18b", 1530, 1612, {{1530, {-.75, -1.9, 1.50}, {-1.02, 3, 1.50}, 2300}, {1612, {-1.10, -1.5, 1.48}, {-1.12, 3, 1.46}, 2350}}, L_LUA2, nt, m18b, c18b, 4.7, 4.3),
    K("S19", 1612, 1680, {{1612, {.15, -2.9, 1.08}, {0, 0, 1.05}, 2000}, {1680, {-.10, -2.6, 1.05}, {0, 0, 1.05}, 2000}}, L_LUA2, mt, m19, c19, 2.9, 2.6, 5, [](double q) { return na_mata(y19(q)); }),
    K("S19b", 1680, 1763, {{1680, {-.10, -4.0, 1.05}, {-.45, 0, 1.02}, 1850}, {1763, {-.60, -3.6, 1.05}, {-.40, 0, 1.02}, 1850}}, L_LUA2, mt, m19b, c19b, 4, 3.6, 5, [](double q) { return V3{x19(q), 0, 0}; }),
    K("S20", 1763, 1897, {{1763, {c_casa(-10) + .2, -11.2, 1.25}, {-.3, 3, 1.9}, 1250}, {1897, {c_casa(-9) + .1, -8.4, 1.75}, {-.25, 3, 2.2}, 1150}}, L_LUA2, nt, m20, c20, 3.6, 7),
    K("S21", 1897, 2035, {{1897, {.45, -2.5, 1.20}, {.16, 1.1, 1.05}, 1850}, {1950, {.32, -2.2, 1.15}, {.12, 1.1, 1.02}, 2050}, {2035, {.12, -1.6, 1.08}, {-.04, 1.05, 1.02}, 2450}}, LD, dn, m21, c21, 3.6, 2.4),
    K("S22", 2035, 2070, {{2035, {.22, -1.1, 1.00}, {.13, 1.05, .86}, 4200}, {2070, {.18, -1.0, .98}, {.13, 1.05, .84}, 4700}}, LD, dn, m21, c22, 2.3, 2.2),
    K("S22b", 2070, 2105, {{2070, {.25, -3.3, 1.15}, {.45, 1.4, 1.20}, 1900}, {2105, {.35, -3.0, 1.12}, {.45, 1.4, 1.18}, 1950}}, L_DIA, di, m22b, c22b, 3.9, 3.6),
    K("S22c", 2105, 2145, {{2105, {.28, -1.9, 1.10}, {.14, 1.05, 1.02}, 1950}, {2145, {.18, -1.8, 1.08}, {.14, 1.05, 1.02}, 2050}}, LD, dn, m21, c22c, 2.9, 2.7),
    K("S23", 2145, 2206, {{2145, {.4, -12.0, 6.2}, {.1, 9, 2.6}, 1000}, {2206, {.6, -11.0, 8.2}, {.1, 11, 1.8}, 1000}}, L_LUA2, nt, m23, c23, 12, 14, 4),
    K("S23b", 2206, 2307, {{2206, {.30, -2.0, 1.75}, {-.10, 5, 1.55}, 1500}, {2307, {.45, -.9, 1.85}, {-.15, 6, 1.65}, 1500}}, L_LUA2, nt, m23b, c23b, 4.8, 5.4),
    K("S24", 2307, 2429, {{2307, {.05, -1.9, 1.60}, {-.50, 3, 1.35}, 2300}, {2429, {-.45, -1.2, 1.45}, {-.52, 3, 1.32}, 2500}}, L_LUA2, nt, m24, c24, 4.9, 4.1),
    K("S25", 2429, 2553, {{2429, {.40, -3.7, 1.55}, {.08, 1.2, 1.25}, 1250}, {2486, {.22, -2.5, 1.20}, {.06, 1.2, 1.10}, 1250}, {2553, {-.12, -2.2, 1.12}, {-.02, 1.2, 1.10}, 1250}}, L_LUA2, mt, m25, c25, 3.4, 2.4, 5, seg1(2486))}; }
}
