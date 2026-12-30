# Sound

Everything is in `som.hpp`, in frames. The voice leads: `film.sh sound` sets the film to -14 LUFS, lowers music under speech, and prints how many dB the voice is above the rest in each sentence. **Keep every sentence at 8 or more.** If one is lower, turn down what plays there.

## Effects

`M.X(sound, frame, dB, side, reverb)` for one sound on the frame of its action. `M.X.amb(sound, from, to, dB)` for a background. Louder is closer to 0: steps -15 to -20, bell -20 to -28, wind -26 to -34, crickets -34 to -40.

| Sound | What |
|---|---|
| `anda(X, from, to, metres(q), dB)` | footsteps; give the same formula as the walk in `film.hpp` |
| `grilos(sec, seed)`, `noite_(sec, seed, g)`, `passaro(seed, hz)` | crickets, night wind (g .55 jungle, 1 open), bird |
| `ghanti_(sec, brightness, seed)`, `sinetinha(seed)` | temple bell, cow bell |
| `fogueira(sec, seed)`, `chuva(sec, seed)`, `trovao(sec, seed)`, `agua(sec, 200, 900, .4, seed)` | fire, rain, thunder, river |
| `coracao()`, `sopro_(sec, out, seed)`, `cochicho(sec, seed)` | heartbeat, breath, whisper |
| `papel(sec, seed, n)`, `moeda(sec, hz)`, `tinido(hz, sec, seed)`, `range_(sec)`, `corrente(seed)` | cloth, coin, bangle, creak, chain |
| `muuu(sec)`, `mee(sec, seed)`, `risada(sec, seed, hz, gap)` | cow, goat, laugh |

`X` in `anda` is `M.X`. No action on the screen, no effect.

## Music

`auto& a = M.musica(framesPerBeat, startFrame);` then

- `a.mel("sopro", bansuri, beat, "D4:1.4 F#4:.6 A4:1.6!", como(1, -16, .2, -7));` melody. `!` = stronger, `-:.5` = pause
- `a.ac("cordas", arco, beat, "D3 A3 F#4", beats, como(.8, -18).at(.9).so(.8).corte(1900));` held chord
- `a.toca("cordas", tanpura, beat, "D2", 3, como(1, -16));` one note
- `bols(a, beat, "B-tNG-tN", .25, -12);` tabla pattern

Instruments: `tanpura` drone, `bansuri` flute, `santoor` plucked strings, `tabla`, `arco` low strings, `timpano`. `como(strength, dB, side, reverb)`. Tracks: `cordas, dedo, sopro, baixo, perc, cel`.

- Home, love, morning: **D E F# A B** (Bhoopali).
- Night, fear, the unknown: **D Eb F# G A Bb** (Bhairav).
- Danger: a low `arco` pair such as "D2 Eb2" with `.corte(800)`, not a loud hit.
- Give each main person or idea one short tune, and bring it back.

## Silence

The strongest moment gets silence. Stop every background before it and mute the music:

```cpp
for (auto& m : M.M) m->mudo.push_back({1117, 1174});
```

## Echo on a ghost's voice

`film.sh echo PROJECT 20.4-22.95 40.5-43.1`, then `sound` and `mux`. Only on the ghost's lines.

You cannot hear the result. Check the numbers, then ask the user to listen with headphones and on a phone.
