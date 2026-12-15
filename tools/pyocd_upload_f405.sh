#!/bin/sh
# Upload a .hex to the AT32F405CCT7 over SWD (ST-Link or DAPLink) with pyOCD (T007).
# Called by the "AT32 pyOCD" upload method of the AT32F405 board (platform.txt, AT32PyOCD405).
#
# Usage: pyocd_upload_f405.sh <sketch.hex>
#
# pyOCD is taken from the data folder's venv first, then from PATH (as pyocd_upload.sh).
# It needs Artery's AT32F402_405 device pack; tools/pyocd_setup.sh installs both from Artery's
# Keil5 AT32MCU add-on. The script picks the newest such pack and looks the target up in it,
# so the target name is not guessed here. The data folder is named AT32_STM32duino for
# historical reasons (the STM32duino variant for these boards shares it). Set AT32_PYOCD_HOME
# to use another folder.
#
# Not tested on hardware yet (the board has not arrived). Pack 2.1.7 lists 102 KB of RAM
# (0x19800) for this part, the chip's size with SRAM parity off, so it is used unpatched.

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
  echo "Run tools/pyocd_setup.sh <Keil5 add-on> first (see the README, \"AT32 pyOCD\")." >&2
  exit 1
fi

# Newest pack by version number (ArteryTek.AT32F402_405_DFP.<a>.<b>.<c>.pack), as pyocd_upload.sh.
PACK=$(ls "$SUPPORT/packs" 2>/dev/null |
  grep '^ArteryTek\.AT32F402_405_DFP\..*\.pack$' |
  sort -t. -k3,3n -k4,4n -k5,5n | tail -n 1)
if [ -z "$PACK" ]; then
  echo "error: no Artery AT32F402_405 pack in \"$SUPPORT/packs\"." >&2
  echo "Run tools/pyocd_setup.sh <Keil5 add-on> first (see the README, \"AT32 pyOCD\")." >&2
  exit 1
fi
PACK="$SUPPORT/packs/$PACK"

TARGET=$("$PYOCD" list --targets --pack "$PACK" 2>/dev/null | awk 'tolower($1) ~ /at32f405cct7/ { print $1; exit }')
if [ -z "$TARGET" ]; then
  echo "error: no AT32F405CCT7 target in $PACK (pyocd list --targets --pack ...)." >&2
  exit 1
fi

echo "pyOCD: $PYOCD"
echo "pack: $PACK, target: $TARGET"
exec "$PYOCD" flash --pack "$PACK" -t "$TARGET" -e sector "$HEX"
