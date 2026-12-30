# Scenes and camera

![a finished film](film-look.jpg)

A scene is a world function (built once), a people function (called every frame), and one line in `scenes()`:

```cpp
scene("S01", 0, 90, {{0, {.55, -3.6, 1.7}, {-.65, 6, 1.85}, 1000}, {90, {.15, -2.4, 2.4}, {-.65, 6, 1.75}, 1000}},
      L_LUA2, NIGHT, w1, s1, 7, 8),
//    name, from, to, camera keys {frame, stands, looks at, lens}, light, mood, world, people, focus distance start, end
```

The end frame of one scene is the start frame of the next. The last one ends at `NF`. Cuts are clean cuts.

- **Lens:** 1000 wide place, 1300 to 1900 person in a place, 2300 to 2900 chest up, 3000 to 4700 hand or object.
- **Move:** always, and slowly: .2 to .6 m in a 2 to 4 second scene. Push in for fear or importance, pull back for loneliness, slide sideways for walking.
- **Focus** is the distance to the person. It must match the real distance from camera to person.
- **Follow** a walker with the last argument: `, 5, [](double q) { return p1(q); }`. The camera keys are then relative to that moving point, so write the position function to start at the walker's path (see S19 in the example).
- Repeat one picture at the start and end so the Short loops.

## People on stage

| Call | Use |
|---|---|
| `an(Q, q, place, size, seed, draw, walk)` | anyone. Breathes and blinks. `walk = ph(metres)` makes them walk |
| `com_luz(Q, q, place, v, draw(c, v, arm), {.passo = ph(metres)}, size)` | anyone with a lit lantern |
| `rl(Q, q, place, v, RamuP, pocketGlow, Mov)` | Ramu only |
| `luz_anda(m, position)` | in the world function: the warm light that goes with the lantern |

Walking: position moves .034 to .040 m per frame and `ph()` gets the metres walked. Feet then match the ground (a step every half metre).

Timing helpers: `sv(q, a, b)` goes smoothly from 0 to 1 between two frames; `fala(q, a, b)` opens and shuts the mouth; use it to switch between `FELIZ` and `CALMO`.

Draw far people first, near people last. `an` has a small sway, so two people never move alike if their seeds differ.

## Atmosphere

- `nevoa(Q, q, place, width, height, strength, "#A8E0E0", seed)` mist, behind or in front of people. Keep it off faces.
- `memoria(Q)` soft pale frame for a memory. `rotulo(Q, q, from, to, "Lok katha")` label near the top.
- `fita(...)` a ribbon of repeated voice, `estilhaco(...)` where it breaks. See S17 to S19b in the example.
- `som(Q, q, place, {frames}, radius)` golden rings from a ringing bell.

Inside the scene functions, do not use random numbers or a clock: each frame is drawn on its own and must come out the same every time. Use `q`.

The full example is `modelos/chhalawa/filme.hpp`.
