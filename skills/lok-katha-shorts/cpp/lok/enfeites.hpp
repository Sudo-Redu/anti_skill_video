// enfeites.hpp : marigolds, oil lamp, pennant. Metres.
#pragma once
#include "historia.hpp"
inline void calendulas(Mundo& m, const vector<V3>& P, No* g = nullptr, double r = .034, const vector<string>& cor = {"#FF9A1F", "#FFC22E", "#FF7A1A"}) {
  auto I = Mundo::ico(3); vector<V3> V; vector<Face> F; vector<F3> C; auto k = cores_lin(cor); double acum = 0, passo = r * 1.45; int n = 0;
  for (size_t i = 0; i + 1 < P.size(); i++) { double L = tam(P[i + 1] - P[i]); while (acum <= L) { V3 c = P[i] + (P[i + 1] - P[i]) * (acum / L); int b = int(V.size()); for (auto& v : I.first) { V.push_back(c + v * (r * (1 + .22 * perlin(F3(v * 5. + c * 40.))))); C.push_back(k[n / 3 % k.size()]); } for (auto& f : I.second) F.push_back({b + f[0], b + f[1], b + f[2]}); acum += passo; n++; } acum -= L; }
  m.malha(V, F, mat("#FFFFFF", {.rug = .9, .esp = .1, .classe = LISA, .vcor = true}), {.pai = g, .liso = 1, .cor = C});
}
inline void diya(Mundo& m, V3 p, No* g = nullptr, double s = 1, bool acesa = true) { m.torno({{.001, .008}, {.045 * s, .004}, {.075 * s, .045 * s}, {.066 * s, .046 * s}, {.04 * s, .02 * s}, {.001, .018 * s}}, p, mat("#B8582E", {.rug = .8}), {.pai = g, .n = 20}); if (acesa) m.torno({{.001, 0}, {.018 * s, .022 * s}, {.012 * s, .055 * s}, {.001, .095 * s}}, {p.x, p.y - .045 * s, p.z + .035 * s}, mat("#FFA42E", {.emi = 1.1}), {.pai = g, .n = 12}); }
/// orange-red pennant on its own pole, height h, length L
inline void bandeira_em(Mundo& m, V3 p, double h = 2, double L = 1) {
  m.cil(.012 + h * .006, h, {p.x, p.y, p.z + h / 2}, mat("#C89A5A", {.rug = .6}), {.n = 12}); m.viva([p, h, L](double q, Malha& M) { vector<V3> V; vector<Face> F; constexpr int N = 14; double a = L * .62; for (int i = 0; i <= N; i++) { double u = double(i) / N, w = .10 * L * u * std::sin(q * .22 - u * 6), z = p.z + h - .04 - a / 2 - .10 * L * u * u; V.push_back({p.x + L * u, p.y + w, z + a / 2 * (1 - u)}); V.push_back({p.x + L * u, p.y + w, z - a / 2 * (1 - u) - .001}); } for (int i = 0; i < N; i++) { int k = i * 2; F.push_back({k + 1, k + 3, k + 2, k}); F.push_back({k, k + 2, k + 3, k + 1}); } Mundo::malha_em(M, V, F, {}, 0); }, {mat("#F0561E", {.rug = .9, .emi = .10, .classe = LISA})});
}
