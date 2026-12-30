// Chhalawa: the finished film, as a full example (33 clips, 85 s).
#include "historia.hpp"
#include "filme.hpp"
#include "som.hpp"
Historia historia() { return {.nq = filme::NF, .clipes = filme::cenas(), .emendas = {}, .som = audio::som}; }
