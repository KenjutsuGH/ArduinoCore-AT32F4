#!/bin/sh
# Upload a .hex to the AT32F405CCT7 over SWD (ST-Link or DAPLink) with pyOCD (T007).
# Called by the "AT32 pyOCD" upload method of the AT32F405 board (platform.txt, AT32PyOCD405).
#
# Usage: pyocd_upload_f405.sh <sketch.hex>
#
# pyOCD is taken from the AT32_STM32duino venv first, then from PATH (as pyocd_upload.sh).
# It needs Artery's AT32F402_405 device pack, which is not installed by anything here:
# get it from Artery's own site (www.arterytek.com, the Keil5 AT32MCU add-on that lists
# AT32F402/405) and copy ArteryTek.AT32F402_405_DFP.<version>.pack into the packs folder
# below. The script picks the newest such pack and looks the target up in it, so the
# target name is not guessed here. Set AT32_PYOCD_HOME to use another folder.
#
# Not tested on hardware yet (the board has not arrived): check the pack's RAM size
# against the chip (96 KB, or 102 KB with SRAM parity off) as was needed for the F403A.

if [ $# -lt 1 ] || [ ! -f "$1" ]; then
  echo "error: no .hex file to upload (got: ${1:-nothing})" >&2
  exit 2
fi
HEX=$1

case "$(uname -s)" in
  Darwin) DEFAULT_HOME="$HOME/Library/Application Support/AT32_STM32duino" ;;
  *) DEFAULT_HOME="${XDG_DATA_HOME:-$HOME/.local/share}/AT32_STM32duino" ;;
esac
SUPPORT=${AT32_PYOCD_HOME:-$DEFAULT_HOME}

PYOCD=
if [ -x "$SUPPORT/pyocd-venv/bin/pyocd" ]; then
  PYOCD="$SUPPORT/pyocd-venv/bin/pyocd"
elif command -v pyocd >/dev/null 2>&1; then
  PYOCD=$(command -v pyocd)
fi
if [ -z "$PYOCD" ]; then
  echo "error: pyOCD not found (looked in \"$SUPPORT/pyocd-venv\" and on PATH)." >&2
  echo "Run AT32_STM32duino/install.sh first, or install pyocd on your PATH." >&2
  exit 1
fi

PACK=
for p in "$SUPPORT/packs"/ArteryTek.AT32F402_405_DFP.*.pack; do
  [ -f "$p" ] && PACK=$p
done
if [ -z "$PACK" ]; then
  echo "error: no Artery AT32F402_405 pack in \"$SUPPORT/packs\"." >&2
  echo "Copy ArteryTek.AT32F402_405_DFP.<version>.pack there from Artery's Keil5 AT32MCU add-on" >&2
  echo "(www.arterytek.com). See the README, \"AT32F405 board\"." >&2
  exit 1
fi

TARGET=$("$PYOCD" list --targets --pack "$PACK" 2>/dev/null | awk 'tolower($1) ~ /at32f405cct7/ { print $1; exit }')
if [ -z "$TARGET" ]; then
  echo "error: no AT32F405CCT7 target in $PACK (pyocd list --targets --pack ...)." >&2
  exit 1
fi

echo "pyOCD: $PYOCD"
echo "pack: $PACK, target: $TARGET"
exec "$PYOCD" flash --pack "$PACK" -t "$TARGET" -e sector "$HEX"
