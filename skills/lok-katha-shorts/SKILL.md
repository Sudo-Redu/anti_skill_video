---
name: lok-katha-shorts
description: Makes vertical animated Shorts and Reels (1080x1920) of Indian folk tales and village stories in one fixed style, flat hand-drawn 2D people with thick ink lines inside a painted 3D world (hill village, night jungle, Devi shrine, river ghat), with word-by-word captions, Indian music and sound effects, all by C++ code and FFmpeg, with no AI video generator. Use when the user wants a lok katha, folk-horror, bhoot, mandir or village story video, an animated Hindi or Hinglish short, a film "like Chhalawa" or "like Temple Bell", has a narration MP3 to turn into an animated short, or wants to change a character, place, scene, sound or render of such a film.
---

# Lok Katha Shorts

`SKILL` below means the folder of this file. One script does everything:

```
sh "SKILL/film.sh" help
```

Always quote paths. Projects live in the user's workspace, never inside `SKILL`. Never edit files in `SKILL`; everything about one story goes in its project folder.

Look at these before designing anything: `references/film-look.jpg` (a finished film), `references/cast.jpg`, `references/places.jpg`.

## Workflow

Do the steps in order. At every **STOP**, show the result and wait for the user's yes. A full render takes an hour or more, so a mistake must be caught in stills, not in the render.

1. **Check the computer.** `film.sh check`. It needs a C++20 compiler and FFmpeg. If one is missing, say what it is, that it is free, and ask before installing.
2. **Story. STOP.** Use the user's story, or write one: 60 to 90 seconds, short spoken sentences, a question or danger in the first 2 seconds, one memorable rule or line at the end. Call it a folk tale ("Lok katha"); never claim it is a true event without a source.
3. **Project.** `film.sh new PROJECT`. This copies a small working three-scene film. For a full 33-shot film to learn from: `film.sh new EXAMPLE --from chhalawa`.
4. **Narration. STOP.** The user records or supplies it. Put the exact spoken words in `roteiro.tsv`, one sentence per line, in Roman letters (Hinglish), never Devanagari. Then `film.sh voice PROJECT recording.mp3`. It cleans the voice, writes captions, and prints the frame of every word. Put the printed film length in `NF` in `film.hpp`.
5. **Scene plan. STOP.** Write a table: scene, start and end frame, place, who, what happens, camera move, sound. One idea per scene, 1.5 to 4.5 seconds each. Cut on the first word of a sentence. Show it as a file the user can edit.
6. **Cast. STOP.** Edit `people.hpp`, then `film.sh study PROJECT` and open `people-stills.jpg`. Read `references/PEOPLE.md` first.
7. **Places. STOP.** Choose from `references/PLACES.md`; show stills with `film.sh stills`.
8. **Scenes.** Write `film.hpp` (read `references/SCENES.md`). After every two or three scenes run `film.sh stills PROJECT S01:20,60 S02:110` and **open `prova.jpg` and look at it**. Check the first and last frame of each scene. Then `film.sh measure PROJECT`: the camera may never stop.
9. **Silent draft. STOP.** `film.sh draft PROJECT` in the background, then `film.sh sheet PROJECT` and look at the sheet yourself before showing the draft.
10. **Sound. STOP.** Write `som.hpp` (read `references/SOUND.md`), run `film.sh sound PROJECT`, then `film.sh mux PROJECT`. Use `mux`; do not run `draft` again just for sound, because any changed code file makes it render every frame again.
11. **Final.** Only after a clear yes. `film.sh final PROJECT --fast` in the background. If it stops, the same command continues where it left off, as long as no code file changed.
12. **Verify.** `film.sh verify PROJECT` and look at a sheet of `final.mp4`. Tell the user you cannot hear audio, and ask them to listen once on a phone. Do not upload anything unless asked.

## Time to expect

On a 2020s laptop, a full-size frame takes about 2 to 3 seconds: 85 seconds of film took 1 h 45 min with `--fast`; the half-size draft took 28 minutes. Jungle, mist and lantern scenes are up to 3 times slower than indoor ones. Measure on the user's computer (`draft` prints the seconds per scene) before promising a time. Keep the laptop plugged in with the lid open.

## Rules of the style

- People are always flat 2D drawings standing in the 3D place. Never model a person in 3D.
- Every main character has one clothing colour that the background does not have.
- Head and face stay clear of the caption, which sits around y = 1376 of 1920.
- Something near the lens, the action in the middle, something far away. Something always moves: mist, fire, lamps, water.
- Night is blue-violet with warm lantern or lamp light on the person. Jungle night is teal. Memories are bright and warm with a soft pale frame (`memoria`).
- Fear comes from silence, stillness and what is not shown. No gore and no loud jump scare.
- Show gods and shrines with respect. Do not make a real community, caste or faith the villain.
- Do not copy another channel's script, characters, pictures or audio. Use only voices the user has the right to use.

## Look at each still and answer

- Is the scene clear without sound, on a phone?
- Is anyone cut off, floating, sunk in the ground, or standing in front of someone else?
- Does the hand really touch the object? Does the lantern light come from the lantern?
- Is the camera angle different from the scene before?

## Captions

`som/legendas.tsv` is start frame, end frame, text, separated by tabs. `voice` rewrites it. Without a narration yet, write it by hand. Captions work in Latin letters only: write Hindi in Roman letters (Hinglish). Devanagari was tested and comes out as empty boxes. If the user asks for it, say so before building anything.

## When something goes wrong

| Sign | Cause and fix |
|---|---|
| It does not compile | The message names the file and line; the full text is in `PROJECT/_obra/erro.txt`. Fix the story file, never the engine |
| `designator order` error | Options in `{.a = , .b = }` must follow the declared order. For `mat`: `.rug, .met, .emi, .esp` |
| Draft starts over from zero | A `.hpp` or `.cpp` changed after the frames were made. For sound use `mux` |
| Word times are wrong | `roteiro.tsv` differs from what is spoken. Correct it and run `voice` again |
| Echo is on the whole voice | Give only the seconds you want: `film.sh echo PROJECT 20.4-22.9`. It always starts from the clean voice |
| A person is huge and blurred | They stand between the camera and the action. Move the camera or the person |
| Disk is full | Finished frames are in `PROJECT/_obra`. Ask the user before deleting them; they can be rendered again |

The engine's own messages are in Portuguese ("compilando" = compiling, "faltam uns 300 s" = about 300 s left, "pronto" = ready, "erro" = error). Tell the user what they mean in the user's language.

## Windows

Use `historia.bat` with the engine's own names: `verificar` (check), `voz` (voice), `som` (sound), `medir` (measure), `prova` (stills), `rascunho` (draft), `final`. For `new`, copy the folder `modelos/starter`. For `study`, set `STUDY=1`, run `prova PROJECT C01:10 C02:70 C03:130`, then clear it. For `--fast` use `--raios 2`. `echo`, `mux`, `sheet` and `verify` are plain FFmpeg commands: read them in `film.sh`. The Windows route comes from the original engine and has not been tested with this style library.

## Licence

Built on the engine "Histórias em código" by LABS, github.com/paullabs. Free to use for videos, including monetised ones, and free to share with this credit. **The skill itself may not be sold**, alone or inside a course, plugin or template. Keep `LICENSE` and `NOTICE.md` in every copy.
