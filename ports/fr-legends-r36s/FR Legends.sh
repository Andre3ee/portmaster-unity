#!/bin/bash
if [ -d "/opt/system/Tools/PortMaster/" ]; then
  controlfolder="/opt/system/Tools/PortMaster"
elif [ -d "/opt/tools/PortMaster/" ]; then
  controlfolder="/opt/tools/PortMaster"
else
  controlfolder="/roms/ports/PortMaster"
fi
source $controlfolder/control.txt
[ -f "$controlfolder/mod_${CFW_NAME}.txt" ] && source "$controlfolder/mod_${CFW_NAME}.txt"
get_controls

GAMEDIR="$(dirname "$(readlink -f "$0")")/frlegends"
cd "$GAMEDIR" || exit 1
exec > "$GAMEDIR/log.txt" 2>&1

fail() {
  echo "ERROR: $1"
  pm_message "FR Legends: $1"
  sleep 10
  pm_finish
  exit 1
}

# first launch: take the game out of the player's own copy in gamedata/
install_game() {
  local src="" f tmp="$GAMEDIR/.setup" base split
  for f in gamedata/*.apks gamedata/*.apkm gamedata/*.xapk; do
    [ -f "$f" ] && { src="$f"; break; }
  done
  [ -n "$src" ] || fail "put your .apks/.apkm/.xapk file in frlegends/gamedata"
  command -v unzip >/dev/null || fail "the unzip command is missing"
  pm_message "FR Legends: setting up the game, please wait..."
  rm -rf "$tmp" lib.new
  mkdir -p "$tmp" lib.new
  unzip -o "$src" '*.apk' -d "$tmp" || fail "cannot read $src"
  split=$(find "$tmp" -name '*arm64_v8a*.apk' | head -1)
  base="$tmp/base.apk"
  [ -f "$base" ] || base="$tmp/com.fengiiley.frlegends.apk"
  [ -f "$base" ] || fail "base APK not found"
  [ -n "$split" ] || fail "arm64_v8a split not found"
  unzip -o -j "$split" 'lib/arm64-v8a/*' -d lib.new || fail "extraction failed (SD card full?)"
  [ -f lib.new/libil2cpp.so ] && [ -f lib.new/libunity.so ] || fail "game libraries missing"
  rm -rf lib
  mv lib.new lib && mv "$base" base.apk || fail "write failed (SD card full?)"
  rm -rf "$tmp"
  echo "setup done"
}
[ -f base.apk ] && [ -f lib/libil2cpp.so ] || install_game

export SDL_GAMECONTROLLERCONFIG="$sdl_controllerconfig"
export UA_POINTER=touch
export UA_FPS=10
chmod +x ua_host64

$GPTOKEYB "ua_host64" &
pm_platform_helper "$GAMEDIR/ua_host64"
./ua_host64 "$GAMEDIR"
echo "exit code: $?"
pm_finish
