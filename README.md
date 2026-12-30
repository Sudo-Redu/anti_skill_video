# Lok Katha Shorts

A skill for **Google Antigravity** that makes animated vertical Shorts and Reels of Indian folk tales. You bring a story and a narration recording. The agent builds the characters, places, camera, captions, music and sound effects with code, and renders a 1080×1920 video on your own computer. It uses no AI video generator and no paid video credits.

![Frames from a finished film](docs/film-look.jpg)

## Install

**Mac or Linux**, for all your Antigravity projects:

```bash
git clone https://github.com/Sudo-Redu/anti_skill_video.git
cd anti_skill_video
sh install.sh
```

For one project only: `sh install.sh --project /path/to/project`

**By hand, any system:** copy the folder `skills/lok-katha-shorts` into `~/.gemini/config/skills/` (all projects) or into `.agents/skills/` inside one project.

**You also need** a C++20 compiler and FFmpeg, both free:

| System | Commands |
|---|---|
| Mac | `xcode-select --install` and `brew install ffmpeg` |
| Ubuntu or Debian | `sudo apt install g++ ffmpeg` |
| Windows | `winget install BrechtSanders.WinLibs.POSIX.UCRT` and `winget install Gyan.FFmpeg` |

To update later: `git pull`, then `sh install.sh` again.

## Use

In Antigravity, type:

> Use lok-katha-shorts to make a video from my story

Give it your story and your narration (MP3, M4A or WAV). It shows you the scene plan, characters, places and a draft, and waits for your approval before the long final render.

## What is inside

![Characters](docs/cast.jpg)
![Places](docs/places.jpg)

- Village people, a priest, a holy man, children and animals, all easy to recolour and change
- Hill village, night jungle, Devi shrine, house, river ghat, lane and temple room
- Word-by-word captions timed to your voice
- Tanpura, bansuri, santoor, tabla, temple bell and night sounds, all made by code
- A small starter story, and the complete film *Chhalawa* (33 shots, 85 seconds) as an example

## Good to know

- **Time.** An 85-second film took about 1 h 45 min to render at full size on the Mac it was made on. A half-size draft took 28 minutes.
- **Captions** work in Latin letters, so write Hindi as Hinglish. Devanagari shows as empty boxes.
- **Tested on** macOS. Linux should work. Windows uses `historia.bat` and is not tested with this library.
- The engine prints its messages in Portuguese; the agent explains them.
- Use only stories, voices and recordings that you have the right to use.

## Licence and credit

Built on [Histórias em código](https://github.com/paullabs/historias-em-codigo), Copyright (c) 2026 LABS ([github.com/paullabs](https://github.com/paullabs)). This is a modified version; [NOTICE.md](NOTICE.md) lists what was added.

You may use it for videos, including monetised ones, and you may change and share it for free with this credit. **You may not sell it**, whole or in part, as a product, course, skill, plugin or template. The full terms are in [LICENSE](LICENSE) (Portuguese).
