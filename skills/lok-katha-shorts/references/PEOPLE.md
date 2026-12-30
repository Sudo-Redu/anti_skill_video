# People

![cast](cast.jpg)

The style: thick dark ink line, three flat tones per colour (`T3{light, base, shadow}`), tube arms, big round head, round eyes. The drawing is about 800 units high with the origin between the feet and **y pointing down**, so up is negative. Size on stage: `.0021` for an adult, `.0016` for a child.

`v` is the view: 0 front, 1 three-quarter turned right, 2 back. To face left, `c.scale(-1, 1)` before drawing view 1.
`Ex` is the face: `CALMO` calm, `FELIZ` happy, `SUSTO` shocked, `TRISTE` sad, `FECHADO` eyes shut.

## Ready people (namespace `novo`)

| Call | Who |
|---|---|
| `homem(c, gen, kurta, dhoti, kurtaTrim, dhotiTrim, shoulderCloth, v, D, E)` | any man; start here for a new one |
| `mulher(c, gen, sari, v, E, D)` | any woman; `Sari{cloth, blouse, border}`. Note E comes before D here |
| `homem1(c, v, ex)`, `homem2(c, v, lantern, ex)` | man in turban; man in blue kurta |
| `avo(c, v, ex)`, `avo_conta(c, ex)` | grandmother with stick; telling a story |
| `menina(c, v, waves, ex)` | girl with plaits |
| `pujari(c, v, key, ex)`, `baba(c, v, seated, ring)`, `barqueiro(c)` | priest, holy man with bell, boatman |
| `ramu(c, v, RamuP)`, `patni(c, v, ex, E, D)` | the couple of Chhalawa. Give a new story its own hero |
| `vaca(c, tail)`, `cabra(...)`, `aranha(c)` | cow, goat, spider, drawn in metres (scale 1), side view. A cow is too wide for `an()` and gets cut off; place it with `gente::poe(Q, q, {1.0, 2.2, .95}, [](Canvas& c) { vaca(c, .2); }, 1, {}, 1.7);` |

## A new person

`Gen` holds the head: `.pele` skin (`PELE`, `CLARA`, `ESCURA`), `.c` hair (`LISO, TRANCAS, COQUE, RASPADO, CURTO, PAGDI`), `.fem`, `.crianca` child, `.velha` old, `.casada` married (sindoor), `.manto` cloth over the head, `.bigode` moustache, `.tilak`, `.queixo` jaw width (.9 to 1.08), `.olhos` eye size (18 to 27), `.pag` turban colours, `.flor` flowers in the hair. See `hero()` and `dadi()` in the starter's `people.hpp`.

Keep age, clothes and colour the same in every scene. A young woman should look young: no lines on the face, eyes 22 or more.

## Arms

`Br{{shoulder, elbow, hand}, handAngle, side, object, openHand}`. Shoulders are near `(±86, -420)`. Right side of the picture: x positive, `side = -1`; left side: x negative, `side = 1`.

```cpp
Br wave{{{80, -426}, {170, -470}, {176, -590}}, 180, -1, nullptr, true};   // open hand up
hero(c, 0, FELIZ, wave);
```

`meio(a, b, t)` blends two arms, so a gesture is `meio(rest, up, sv(q, 40, 52))`. Objects for the hand: `lalten_n` (lantern), `chave_n` (key), `bengala_n` (stick). A hand going into a pocket needs the pocket drawn again over it (`bolso_frente` in `stage.hpp`).
