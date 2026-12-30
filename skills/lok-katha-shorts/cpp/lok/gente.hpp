// gente.hpp : brush-drawn people with real proportions (no round heads, no tube limbs). Drawn in metres: origin between the feet, x to the right, y DOWN (head is negative).
#pragma once
#include <optional>
#include "historia.hpp"
#include "ator.hpp"
namespace gente {
inline const string LI = "#3A1C1E";                     // line colour
struct Pele { string luz, base, somb, fundo; };
inline const Pele PBABA{"#EDB482", "#D2915E", "#A9673F", "#7A402C"};
inline Linha move(Linha P, V2 d) { for (auto& p : P) p = p + d; return P; }
inline Linha esp(const Linha& P) { Linha R = P; for (int i = int(P.size()) - 1; i >= 0; i--) if (std::fabs(P[i].x) > 1e-6) R.push_back({-P[i].x, P[i].y}); return R; }   // half outline (top to bottom, right side) -> whole
/// brush line: thin at both ends
inline void pinc(Canvas& c, const Linha& P, double w, const string& cor = LI, double a = 1) { vector<double> W; int n = int(P.size()); for (int i = 0; i < n; i++) W.push_back(w * (i == 0 || i == n - 1 ? .25 : 1)); traco(c, P, W, cor, a, 30); }
/// limb: outline, colour, then a soft shadow side
inline void membro_(Canvas& c, const Linha& P, vector<double> W, const string& cor, const string& somb, double e = .009) { auto G = W, H = W; for (auto& w : G) w += 2 * e; for (auto& w : H) w *= .34; traco(c, P, G, LI, 1, 40); traco(c, P, W, cor, 1, 40); Linha Q = P; for (size_t i = 0; i < Q.size(); i++) Q[i] = Q[i] + V2{W[i] * .28, W[i] * .06}; Paint z = S(H[H.size() / 2] * 1.1, somb, .42); z.borrao = W[0] * .12; c.drawPath(cur(Q), z); }
struct Dedo { Linha p; double w; };
/// hand made of palm and jointed fingers: one outline round everything, then skin, then the creases
inline void mao_(Canvas& c, V2 P, double ang, double lado, const Pele& k, const Linha& palma, const vector<Dedo>& D, const vector<Linha>& vinco = {}, double s = 1) {
  constexpr double e = .0065; c.save(); c.translate(P.x, P.y); c.rotate(ang); c.scale(s * lado, s); Path q = cur(palma, true, .56); c.drawPath(q, F(LI)); c.drawPath(q, S(2 * e, LI)); for (auto& d : D) { traco(c, d.p, vector<double>(d.p.size(), d.w + 2 * e), LI); }
  c.drawPath(q, F(k.base)); for (auto& d : D) { traco(c, d.p, vector<double>(d.p.size(), d.w), k.base); Linha u = d.p; for (auto& p : u) p = p + V2{-d.w * .20, 0}; traco(c, u, vector<double>(u.size(), d.w * .28), k.luz, .55); } for (auto& v : vinco) pinc(c, v, .0052, k.fundo); c.restore();
}
/// relaxed hand hanging from the wrist, fingers toward +y. lado 1 = thumb on the left
inline void mao_solta(Canvas& c, V2 P, double ang, double lado, const Pele& k, double s = 1) { mao_(c, P, ang, lado, k, {{-.026, -.01}, {-.040, .035}, {-.040, .080}, {0, .092}, {.040, .080}, {.040, .030}, {.026, -.01}}, {{{{-.032, .078}, {-.034, .112}, {-.026, .142}}, .0205}, {{{-.011, .084}, {-.011, .124}, {-.005, .158}}, .0210}, {{{.011, .084}, {.012, .120}, {.013, .150}}, .0205}, {{{.031, .076}, {.033, .104}, {.030, .128}}, .0180}, {{{-.034, .026}, {-.058, .056}, {-.056, .090}}, .0225}}, {{{-.021, .084}, {-.022, .118}}, {{0, .088}, {.001, .128}}, {{.021, .084}, {.023, .114}}, {{-.040, .040}, {-.034, .066}}}, s); }
/// hand resting palm down (on a knee), foreshortened, fingers toward +y and slightly spread
inline void mao_joelho(Canvas& c, V2 P, double ang, double lado, const Pele& k, double s = 1) { mao_(c, P, ang, lado, k, {{-.026, -.02}, {-.042, .022}, {-.040, .056}, {0, .068}, {.040, .054}, {.040, .015}, {.026, -.02}}, {{{{-.032, .052}, {-.041, .080}, {-.043, .108}}, .0205}, {{{-.011, .058}, {-.014, .092}, {-.014, .124}}, .0210}, {{{.011, .058}, {.014, .090}, {.015, .120}}, .0205}, {{{.031, .050}, {.039, .076}, {.043, .100}}, .0180}, {{{-.032, .008}, {-.060, .026}, {-.072, .054}}, .0225}}, {{{-.022, .058}, {-.028, .086}}, {{0, .062}, {0, .094}}, {{.021, .058}, {.027, .084}}, {{-.012, .030}, {-.010, .046}}, {{.010, .030}, {.011, .046}}}, s); }
/// small brass prayer bell, held by its handle. origin = middle of the fist, mouth of the bell toward +y
inline void ghanti(Canvas& c, V2 P, double ang, double s = 1, double badalo = 0) {
  c.save(); c.translate(P.x, P.y); c.rotate(ang); c.scale(s); const Cores O{"#8A5418", "#F6C84E", "#FFF0A8", "#E0A030", "#8E5618"}; auto g = [&](double w) { return F(gl({-w, 0}, {w, 0}, O, {0, .22, .38, .66, 1})); };
  cheio(c, cur(esp({{0, -.118}, {.014, -.112}, {.019, -.096}, {.010, -.080}, {.018, -.070}, {.018, -.062}}), true, .56), g(.02), .009, LI); cheio(c, ret(-.010, -.066, .010, .070), g(.012), .009, LI); for (double y : {.052, .066}) cheio(c, ret(-.020, y - .006, .020, y + .006, .005), g(.02), .008, LI);
  c.save(); c.rotate(badalo); cheio(c, el(0, .205, .016, .018), g(.016), .009, LI); c.restore(); Path q = cur(esp({{0, .070}, {.030, .076}, {.050, .100}, {.056, .140}, {.066, .168}, {.084, .188}, {.084, .197}, {0, .206}}), true, .56); c.drawPath(q, g(.082)); c.save(); c.clipPath(q); for (double y : {.112, .120}) c.drawPath(cur({{-.09, y - .006}, {0, y + .006}, {.09, y - .006}}), S(.0035, "#8A5418", .8)); c.drawPath(cur({{-.10, .166}, {0, .180}, {.10, .166}}), S(.010, "#8A5418", .45)); pinc(c, {{-.026, .088}, {-.030, .125}, {-.040, .165}}, .012, "#FFFBE0", .9); c.restore(); c.drawPath(q, S(.0125, LI)); c.restore();
}
/// fist round an upright handle: four fingers wrap across, thumb over them. origin = middle of the fist
inline void punho(Canvas& c, V2 P, double ang, double lado, const Pele& k, double s = 1) { mao_(c, P, ang, lado, k, {{-.052, -.034}, {-.020, -.046}, {.022, -.044}, {.034, -.010}, {.030, .036}, {-.006, .050}, {-.046, .040}, {-.058, .004}}, {{{{-.020, -.030}, {.014, -.036}, {.034, -.026}}, .0230}, {{{-.020, -.008}, {.018, -.013}, {.040, -.004}}, .0235}, {{{-.020, .014}, {.017, .010}, {.037, .018}}, .0225}, {{{-.018, .034}, {.012, .031}, {.030, .037}}, .0200}, {{{-.046, .004}, {-.030, -.034}, {.002, -.052}}, .0245}}, {{{-.012, -.020}, {.034, -.017}}, {{-.012, .002}, {.036, .006}}, {{-.012, .024}, {.032, .027}}, {{-.036, -.006}, {-.022, -.034}, {.000, -.040}}}, s); }
inline void contas(Canvas& c, const Linha& P, double r = .0125, const string& a = "#8A3E1E", const string& b = "#5A2414") { double ac = 0; Linha Q; { int n = 80, m = int(P.size()); for (int k = 0; k < n; k++) { double u = double(m - 1) * k / (n - 1); int i = limita(int(u), 0, m - 2); double f = u - i; V2 A = P[max(i - 1, 0)], B = P[i], C = P[i + 1], D = P[min(i + 2, m - 1)]; Q.push_back((B * 2 + (C - A) * f + (A * 2 - B * 5 + C * 4 - D) * (f * f) + (B * 3 - A - C * 3 + D) * (f * f * f)) * .5); } } for (size_t i = 0; i + 1 < Q.size(); i++) { double L = tam(Q[i + 1] - Q[i]); while (ac <= L) { V2 p = Q[i] + (Q[i + 1] - Q[i]) * (ac / L); c.drawPath(el(p.x, p.y, r + .004, r + .004), F(LI)); c.drawPath(el(p.x, p.y, r, r), F(gr({p.x - r * .3, p.y - r * .3}, r * 1.4, {"#C87848", a, b}, {0, .5, 1}))); ac += r * 1.95; } ac -= L; } }
}
