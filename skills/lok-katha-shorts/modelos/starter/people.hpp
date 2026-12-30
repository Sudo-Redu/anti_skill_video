// people.hpp : the cast of this story. Change names, colours and faces here.
// v: 0 front, 1 three-quarter turned right, 2 back. For left, mirror with c.scale(-1, 1).
// D = the arm on the right of the picture, E = the arm on the left. Leave out for a relaxed arm.
#pragma once
#include "lok/stage.hpp"
namespace filme {
using namespace novo;   // Ex: CALMO calm, FELIZ happy, SUSTO shocked, TRISTE sad, FECHADO eyes shut
typedef std::optional<Br> Arm;
/// the hero: teal kurta, a colour no background has. T3 = light, base, shadow
inline void hero(Canvas& c, int v, Ex e = CALMO, Arm D = {}, Arm E = {}) {
  Gen g; g.pele = PELE; g.c = CURTO; g.bigode = true; g.queixo = 1.0; g.e = e;                                  // skin, hair, moustache, jaw width, face
  homem(c, g, {"#8FE0D2", "#2F9E92", "#175A58"}, {"#FFF6E4", "#EBD8B4", "#BC9A70"}, "#F2B93A", "#F2B93A", true, v, D, E);   // kurta, dhoti, kurta trim, dhoti trim, shoulder cloth
}
/// an old woman of the village
inline void dadi(Canvas& c, int v, Ex e = CALMO, Arm D = {}, Arm E = {}) { Gen g = G_avo(); g.e = e; mulher(c, g, S_avo(), v, E, D); }
}
