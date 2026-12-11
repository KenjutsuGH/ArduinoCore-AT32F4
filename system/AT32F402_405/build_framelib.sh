#!/bin/sh
# Builds variants/AT32F405CCT7/FrameLib.a from Artery's AT32F402/405 firmware library
# in system/AT32F402_405/Drivers (T007). The AT32F403A board uses a prebuilt FrameLib.a
# in the same way; this script makes the F405 one reproducible.
#
# Usage: sh system/AT32F402_405/build_framelib.sh [path/to/arm-none-eabi-gcc]
#
# The compiler defaults to the xpack-arm-none-eabi-gcc 13.2.1-1.1 that the core uses
# (Arduino15 packages folder), then to arm-none-eabi-gcc on PATH. The flags match the
# C flags in platform.txt, so the archive is built the way the core's own C files are.

set -e
HERE=$(cd "$(dirname "$0")" && pwd)
REPO=$(cd "$HERE/../.." && pwd)
VARIANT=$REPO/variants/AT32F405CCT7
SRC=$HERE/Drivers/Firmware/src

CC=$1
if [ -z "$CC" ]; then
  for d in "$HOME/Library/Arduino15/packages"/*/tools/xpack-arm-none-eabi-gcc/13.2.1-1.1/bin \
           "$HOME/.arduino15/packages"/*/tools/xpack-arm-none-eabi-gcc/13.2.1-1.1/bin; do
    [ -x "$d/arm-none-eabi-gcc" ] && CC=$d/arm-none-eabi-gcc && break
  done
fi
[ -z "$CC" ] && CC=$(command -v arm-none-eabi-gcc || true)
if [ -z "$CC" ]; then
  echo "error: arm-none-eabi-gcc not found" >&2
  exit 1
fi
AR=$(dirname "$CC")/arm-none-eabi-ar
[ -x "$AR" ] || AR=arm-none-eabi-ar

OBJ=$(mktemp -d)
trap 'rm -rf "$OBJ"' EXIT

echo "compiler: $CC"
"$CC" --version | head -n 1
for c in "$SRC"/*.c; do
  "$CC" -mcpu=cortex-m4 -mthumb -Wall -std=gnu11 -ffunction-sections -g -Os -fno-exceptions \
    -ffile-prefix-map="$REPO"=. \
    -DAT32F405CCT7 -DAT32F402_405_SERIES \
    -I"$HERE/Drivers/CMSIS/Include" -I"$HERE/Drivers/Firmware/inc" -I"$VARIANT" \
    -c "$c" -o "$OBJ/$(basename "$c" .c).o"
done
rm -f "$VARIANT/FrameLib.a"
# D: deterministic (no timestamps or owners), so the same sources give the same archive
"$AR" rcsD "$VARIANT/FrameLib.a" "$OBJ"/*.o
echo "built $VARIANT/FrameLib.a ($(ls "$OBJ" | wc -l | tr -d ' ') objects)"
