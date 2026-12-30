#!/bin/sh
# film.sh : one command for everything (Mac and Linux). On Windows use historia.bat (see SKILL.md).
#   check                                  is the C++ compiler and FFmpeg there?
#   new PROJECT [--from starter|chhalawa]  start a story from a template
#   study PROJECT                          stills of the cast (people-stills.jpg), for approval
#   stills PROJECT S01:20,60 S02:110       a few frames of the film on one sheet (prova.jpg)
#   voice PROJECT recording.mp3            clean the narration and time every word (needs roteiro.tsv)
#   echo PROJECT 20.4-22.95 40.5-43.1      light echo on those seconds of the voice only
#   sound PROJECT                          music and effects by code, mixed under the voice
#   measure PROJECT                        does the camera ever stop?
#   draft PROJECT                          whole film at half size
#   mux PROJECT                            put the sound on the finished draft, without rendering again
#   sheet PROJECT [film.mp4]               contact sheet of a film (sheet.jpg), to look at every scene
#   final PROJECT [--fast] [--only S02]    1080x1920. --fast: less light sampling, about a third quicker
#   verify PROJECT                         check the finished film: size, length, black or frozen parts, loudness
# To leave part of the computer free: NUCLEOS=6 film.sh draft PROJECT
set -e
A=$(cd "$(dirname "$0")" && pwd); H="$A/historia.sh"; FF=${FFMPEG:-ffmpeg}
die() { echo "ERROR: $1" >&2; exit 1; }
C=${1:-help}; [ $# -gt 0 ] && shift; P=${1:-}
case "$C" in
  help|-h|--help) sed -n '2,17p' "$0" | cut -c3-; exit 0;;
  check) exec sh "$H" verificar;;
  new) [ -n "$P" ] || die "name the project folder"; M=starter; [ "${2:-}" = "--from" ] && M=${3:-}; [ -d "$A/modelos/$M" ] || die "no template $M (starter, chhalawa)"; [ ! -e "$P" ] || die "$P already exists; choose another name"; mkdir -p "$P"; cp -R "$A/modelos/$M/." "$P/"; echo "created $P. Edit: roteiro.tsv, people.hpp, film.hpp, som.hpp"; exit 0;;
esac
[ -n "$P" ] || die "name the project folder"; [ -f "$P/historia.cpp" ] || die "$P has no historia.cpp. Start with: film.sh new $P"; shift
D="$P/draft.mp4"; F="$P/final.mp4"
case "$C" in
  study) STUDY=1 sh "$H" prova "$P" C01:10 C02:70 C03:130 --limpo; mv "$P/prova.jpg" "$P/people-stills.jpg"; echo "look at $P/people-stills.jpg";;
  stills) sh "$H" prova "$P" "$@"; echo "look at $P/prova.jpg";;
  voice) [ -f "${1:-}" ] || die "give the recording file"; sh "$H" voz "$P" "$1"; rm -f "$P/som/voz-clean.wav";;
  echo) [ -f "$P/som/voz.wav" ] || die "run voice first"; [ $# -gt 0 ] || die "give the seconds, like 20.4-22.9"; [ -f "$P/som/voz-clean.wav" ] || cp "$P/som/voz.wav" "$P/som/voz-clean.wav"
    G="[0]aformat=channel_layouts=stereo[dry];"; M="[dry]"; i=0
    for r in "$@"; do a=${r%-*}; b=${r#*-}; ok=$(awk "BEGIN{print ($b>$a+.2)}"); [ "$ok" = 1 ] || die "bad range $r"; ms=$(awk "BEGIN{printf \"%d\", $a*1000}"); fo=$(awk "BEGIN{print $b-$a-.05}")
      for e in "150 190 .36" "330 390 .21" "560 620 .11"; do set -- $e; G="$G[0]atrim=$a:$b,asetpts=PTS-STARTPTS,afade=t=in:d=0.02,afade=t=out:st=$fo:d=0.05,highpass=f=260,lowpass=f=3600,aformat=channel_layouts=stereo,adelay=$((ms + $1))|$((ms + $2)),volume=0$3[e$i];"; M="$M[e$i]"; i=$((i + 1)); done; done
    "$FF" -v error -y -i "$P/som/voz-clean.wav" -filter_complex "$G${M}amix=inputs=$((i + 1)):normalize=0:duration=first[o]" -map '[o]' -c:a pcm_f32le -ar 48000 "$P/som/voz.wav"; echo "echo added. Now: film.sh sound $P";;
  sound) sh "$H" som "$P" "$@";;
  measure) sh "$H" medir "$P" "$@";;
  draft) sh "$H" rascunho "$P" --saida "$D" "$@";;
  mux) [ -f "$D" ] || die "no draft yet"; [ -f "$P/som/mix.wav" ] || die "no sound yet: film.sh sound $P"; "$FF" -v error -y -i "$D" -i "$P/som/mix.wav" -map 0:v -map 1:a -c:v copy -c:a aac -b:a 224k "$P/draft-with-sound.mp4"; echo "ready: $P/draft-with-sound.mp4";;
  sheet) V=${1:-$D}; [ -f "$V" ] || die "no film $V"; n=$(ffprobe -v error -select_streams v -show_entries stream=nb_frames -of csv=p=0 "$V" | tr -dc 0-9); s=$((n / 40 + 1)); "$FF" -v error -y -i "$V" -vf "select='not(mod(n,$s))',scale=216:-2,tile=10x4" -frames:v 1 "$P/sheet.jpg"; echo "look at $P/sheet.jpg (one picture every $s frames)";;
  final) set -- "$@" --; while [ "$1" != "--" ]; do case "$1" in --fast) set -- "$@" --raios 2;; --only) set -- "$@" --so;; *) set -- "$@" "$1";; esac; shift; done; shift; sh "$H" final "$P" --saida "$F" "$@";;
  verify) V=${1:-$F}; [ -f "$V" ] || die "no film $V"; ffprobe -v error -show_entries stream=codec_name,width,height,nb_frames,duration -of csv=p=0 "$V"; "$FF" -hide_banner -i "$V" -vf "scale=270:-2,blackdetect=d=0.1:pix_th=0.05,freezedetect=n=0.0003:d=0.4" -af ebur128=peak=true -f null - 2>&1 | grep -E 'black_start|freeze_start|I:  |Peak:' | tail -12; echo "expected: 1080x1920, about -14 LUFS, no black_start and no freeze_start lines";;
  *) die "unknown command $C. Run film.sh help";;
esac
