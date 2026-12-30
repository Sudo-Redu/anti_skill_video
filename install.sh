#!/bin/sh
# Installs or updates the skill for Google Antigravity (Mac and Linux).
#   sh install.sh                    for all your Antigravity projects
#   sh install.sh --project FOLDER   for one project only
set -e
SRC="$(cd "$(dirname "$0")" && pwd)/skills/lok-katha-shorts"
case "${1:-}" in
  "") BASE="$HOME/.gemini/config/skills";;
  --project) [ -d "${2:-}" ] || { echo "ERROR: give an existing project folder" >&2; exit 1; }; BASE="$2/.agents/skills";;
  *) sed -n '2,4p' "$0" | cut -c3-; exit 1;;
esac
mkdir -p "$BASE/lok-katha-shorts"
cp -R "$SRC/." "$BASE/lok-katha-shorts/"
echo "Installed in $BASE/lok-katha-shorts"
sh "$BASE/lok-katha-shorts/film.sh" check || { echo "Install what is marked FALTA (missing) above, then you are ready."; exit 0; }
echo "Ready. In Antigravity, type: Use lok-katha-shorts to make a video from my story"
