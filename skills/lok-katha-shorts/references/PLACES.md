# Places

![places](places.jpg)

In the picture, left to right. Top: `lugar_obra`, `lugar_vale`, `lugar_mata`, `lugar_dentro`, `ghatw::lugar_nascer`, `ghatw::lugar_santuario`. Bottom: `ghatw::lugar_gali`, `ghatw::lugar_sala`, `lugar_trilha` twice, `lugar_mandir` twice.

Metres: x right, y away from the camera, z up. Call one in the world function of a scene. Paths have a centre line `c_...(y)` and a ground height `h_...(x, y)`: use them to put feet on the ground.

| Call | Place | Feet at | Mood |
|---|---|---|---|
| `lugar_obra(m, night)` | work site, brick wall, ladder | z .02, near y 0 to 1.6 | `DUSK`, `L_POR` |
| `lugar_trilha(m)` | hill path to a far house | `{c_trilha(y), y, h_trilha(c_trilha(y), y)}` | `NIGHT` |
| `lugar_vale(m)` | many paths from above | `c_vale(i, y)`, `h_vale` | `NIGHT` |
| `lugar_beira(m)` | path meets the wall of trees | `{c_beira(y), y, .02}` | `NIGHT` |
| `lugar_mandir(m, day)` | red Devi shrine with bell | `{-.55, .55, .02}` stands before it | `NIGHT` or `DAY` |
| `lugar_mata(m)` | jungle path at night | `na_mata(y)` | `JUNGLE` |
| `lugar_lado(m)` | same jungle from the side | `{x, y_lado(x), .02}` | `JUNGLE` |
| `lugar_saida(m)` | out of the trees, house ahead | see S20 of the example | `NIGHT` |
| `lugar_casa(m, day)` | hill house and yard | porch: y about 2.9, z .40; yard: z 0 | `NIGHT` or `DAY` |
| `lugar_dentro(m)` | inside: stove, pots, lamp | y about 1.1, z 0 | `INDOOR`, `L_INDOOR` |

Second world, with `#include "lok/ghat_places.hpp"` and the prefix `ghatw::`: `lugar_nascer` sunrise ghat with boats, `lugar_santuario` river shrine at night, `lugar_degraus` steps at dusk, `lugar_gali` lane with doors, `lugar_sala` temple room with chest, `lugar_cheia` flood at night, `lugar_enchente` storm, `lugar_hoje` sunset. Light directions: `ghatw::S_NASCER`, `S_POR`, `S_LUA`.

## Adding to a place

```cpp
inline void w4(Mundo& m) { lugar_casa(m); fogo(m, {.05, -.95, 0}, 1.0, 30); m.luz({-.4, 1.6, 1.7}, 7, "#FFC890", .2); }
```

`fogo` open fire, `diyas(m, points)` oil lamps, `devi_mandir`, `portal_sino` bell gate, `casa_serra` house, `muro` stone wall, `deodares`/`bosque` trees, `tronco` old trunk, `relva` grass, `lalten_3d` lantern, `trouxa` bundle, `petalas` petals. Raw shapes (`m.caixa` box, `m.cil` cylinder, `m.torno` turned shape, `m.tubo`) are in `engine/PECAS.md`, in Portuguese.

End a new place with `contornos(m)` so it gets the ink outline. Write new places in the project's own file, and show a still before using them.

Trees and lamps cost render time: keep `m.luz` to about six per scene.
