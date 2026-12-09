#!/bin/sh
# Upload a .hex to the AT32F403A over SWD (ST-Link or DAPLink) with pyOCD.
# Called by the "AT32 pyOCD" upload method (platform.txt).
#
# Usage: pyocd_upload.sh <sketch.hex>
#
# pyOCD is taken from the AT32_STM32duino venv first, then from PATH. The patched
# Artery pack (SRAM 96 KB) is required; AT32_STM32duino/install.sh makes both.
# Set AT32_PYOCD_HOME to use another folder than the default one.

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
PACK="$SUPPORT/packs/ArteryTek.AT32F403A_407_DFP.2.0.9.ram96.pack"

if [ -z "$PYOCD" ]; then
  echo "error: pyOCD not found (looked in \"$SUPPORT/pyocd-venv\" and on PATH)." >&2
  echo "Run AT32_STM32duino/install.sh first." >&2
  exit 1
fi
if [ ! -f "$PACK" ]; then
  echo "error: patched Artery pack not found: $PACK" >&2
  echo "Run AT32_STM32duino/install.sh first." >&2
  exit 1
fi

echo "pyOCD: $PYOCD"
exec "$PYOCD" flash --pack "$PACK" -t _at32f403acgu7 -e sector "$HEX"
