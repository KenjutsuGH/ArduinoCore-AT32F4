#!/bin/sh
# Upload a .bin through the Artery ROM USB DFU bootloader (VID:PID 2e3c:df11), flash at 0x08000000.
# Used by the AT32F403A BlackPill and the AT32F405 core board, which share that ID and address.
# Called by the "AT32 dfu-util" upload method (platform.txt).
#
# Usage: dfu_upload.sh <sketch.bin>
#
# dfu-util is taken from PATH first, then from the STM32 boards package
# (~/Library/Arduino15/packages/STMicroelectronics/tools/STM32Tools/<version>/macosx/dfu-util).
# Put the board in DFU mode first: hold BOOT0, tap reset, release BOOT0.
# On the AT32F405 core board the BOOT0 button is labelled KEY.

if [ $# -lt 1 ] || [ ! -f "$1" ]; then
  echo "error: no .bin file to upload (got: ${1:-nothing})" >&2
  exit 2
fi
BIN=$1

DFU=
if command -v dfu-util >/dev/null 2>&1; then
  DFU=$(command -v dfu-util)
else
  for d in "$HOME/Library/Arduino15/packages/STMicroelectronics/tools/STM32Tools"/*/macosx/dfu-util \
           "$HOME/.arduino15/packages/STMicroelectronics/tools/STM32Tools"/*/linux/dfu-util; do
    [ -x "$d" ] && DFU=$d
  done
fi
if [ -z "$DFU" ]; then
  echo "error: dfu-util not found on PATH or in the STM32 boards package." >&2
  echo "Install it (macOS: brew install dfu-util) or install the STM32 boards package." >&2
  exit 1
fi

echo "dfu-util: $DFU"
if ! "$DFU" -l 2>/dev/null | grep -q "2e3c:df11"; then
  echo "error: no DFU device 2e3c:df11 found. Hold BOOT0 (the KEY button on the AT32F405 board), tap reset, release BOOT0, then upload again." >&2
  exit 1
fi
exec "$DFU" -d 2e3c:df11 -a 0 -s 0x08000000:leave -D "$BIN"
