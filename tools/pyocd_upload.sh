#!/bin/sh
# Upload a .hex to the AT32F403A over SWD (ST-Link or DAPLink) with pyOCD.
# Called by the "AT32 pyOCD" upload method (platform.txt).
#
# Usage: pyocd_upload.sh <sketch.hex>
#
# pyOCD is taken from the data folder's venv first, then from PATH. A patched Artery pack
# (SRAM 96 KB, *.ram96.pack) is required, and the newest one is used. tools/pyocd_setup.sh
# makes both. The data folder is named AT32_STM32duino for historical reasons (the STM32duino
# variant for these boards shares it). Set AT32_PYOCD_HOME to use another folder.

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
# Newest patched pack by version number (ArteryTek.AT32F403A_407_DFP.<a>.<b>.<c>.ram96.pack).
PACK=$(ls "$SUPPORT/packs" 2>/dev/null |
  grep '^ArteryTek\.AT32F403A_407_DFP\..*\.ram96\.pack$' |
  sort -t. -k3,3n -k4,4n -k5,5n | tail -n 1)

if [ -z "$PYOCD" ]; then
  echo "error: pyOCD not found (looked in \"$SUPPORT/pyocd-venv\" and on PATH)." >&2
  echo "Run tools/pyocd_setup.sh <Keil5 add-on> first (see the README, \"AT32 pyOCD\")." >&2
  exit 1
fi
if [ -z "$PACK" ]; then
  echo "error: no patched AT32F403A_407 pack (*.ram96.pack) in \"$SUPPORT/packs\"." >&2
  echo "Run tools/pyocd_setup.sh <Keil5 add-on> first (see the README, \"AT32 pyOCD\")." >&2
  exit 1
fi
PACK="$SUPPORT/packs/$PACK"

echo "pyOCD: $PYOCD"
echo "pack: $PACK"
exec "$PYOCD" flash --pack "$PACK" -t _at32f403acgu7 -e sector "$HEX"
