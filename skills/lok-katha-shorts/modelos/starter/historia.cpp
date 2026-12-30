// Entry point. STUDY=1 shows the cast (film.sh study); otherwise the film.
#include "historia.hpp"
#include "film.hpp"
#include "som.hpp"
Historia historia() { bool study = getenv("STUDY"); return {.nq = study ? 180 : filme::NF, .clipes = study ? filme::study() : filme::scenes(), .emendas = {}, .som = audio::som}; }
