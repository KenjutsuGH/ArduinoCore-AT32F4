#!/bin/sh
# One-time setup for the "AT32 pyOCD" upload method, both boards (macOS and Linux).
#
# Usage: sh pyocd_setup.sh <Keil5 AT32MCU add-on .zip | unzipped add-on folder | one .pack>
#
# The add-on is Artery's download: the AT32F405 or AT32F403A product page, Resource > Pack,
# "2_Keil 5". Safe to run again, for example with the other chip's pack or a newer add-on.
#
# The data folder is named AT32_STM32duino for historical reasons: the STM32duino variant for
# these boards used it first and still shares it, so existing setups keep working.
#   macOS:  ~/Library/Application Support/AT32_STM32duino
#   Linux:  ${XDG_DATA_HOME:-~/.local/share}/AT32_STM32duino
# Set AT32_PYOCD_HOME to use another folder (the upload scripts read the same variable).

set -eu

PYOCD_VERSION="0.46.1"

if [ $# -ne 1 ]; then
  echo "usage: sh pyocd_setup.sh <Keil5 AT32MCU add-on .zip | unzipped add-on folder | .pack>" >&2
  exit 2
fi
SRC=$1
if [ ! -e "$SRC" ]; then
  echo "error: not found: $SRC" >&2
  exit 2
fi
if ! command -v python3 >/dev/null 2>&1; then
  echo "error: python3 not found; install Python 3 first." >&2
  exit 1
fi

HERE=$(cd "$(dirname "$0")" && pwd)
case "$(uname -s)" in
  Darwin) DEFAULT_HOME="$HOME/Library/Application Support/AT32_STM32duino" ;;
  *) DEFAULT_HOME="${XDG_DATA_HOME:-$HOME/.local/share}/AT32_STM32duino" ;;
esac
SUPPORT=${AT32_PYOCD_HOME:-$DEFAULT_HOME}
VENV="$SUPPORT/pyocd-venv"
PACKS="$SUPPORT/packs"

TMP=$(mktemp -d)
trap 'rm -rf "$TMP"' EXIT

# 1. Copy the newest pack of each family out of the source into $TMP (by file name only).
python3 -I - "$SRC" "$TMP" <<'PY'
import os
import re
import sys
import zipfile

src, out = sys.argv[1], sys.argv[2]
wanted = re.compile(r"ArteryTek\.(AT32F403A_407|AT32F402_405)_DFP\.(\d+)\.(\d+)\.(\d+)\.pack\Z")
newest = {}


def offer(name, read):
    m = wanted.match(name)
    if m:
        family, version = m.group(1), tuple(int(n) for n in m.group(2, 3, 4))
        if family not in newest or version > newest[family][0]:
            newest[family] = (version, name, read)


def read_file(path):
    with open(path, "rb") as f:
        return f.read()


try:
    if os.path.isdir(src):
        for folder, _, names in os.walk(src):
            for name in names:
                offer(name, lambda p=os.path.join(folder, name): read_file(p))
    elif src.lower().endswith(".zip"):
        z = zipfile.ZipFile(src)
        for entry in z.namelist():
            if not entry.startswith("__MACOSX/"):
                offer(entry.rsplit("/", 1)[-1], lambda e=entry: z.read(e))
    else:
        offer(os.path.basename(src), lambda: read_file(src))
    for _, name, read in newest.values():
        with open(os.path.join(out, name), "wb") as f:
            f.write(read())
except (OSError, zipfile.BadZipFile) as e:
    sys.exit("error: cannot read %s: %s" % (src, e))
PY

F403A=
F405=
for p in "$TMP"/ArteryTek.AT32F403A_407_DFP.*.pack; do
  if [ -f "$p" ]; then F403A=$p; fi
done
for p in "$TMP"/ArteryTek.AT32F402_405_DFP.*.pack; do
  if [ -f "$p" ]; then F405=$p; fi
done
if [ -z "$F403A" ] && [ -z "$F405" ]; then
  echo "error: no ArteryTek.AT32F403A_407_DFP or AT32F402_405_DFP pack in $SRC" >&2
  echo "Give the Keil5 AT32MCU add-on (.zip or unzipped folder) or one of those .pack files." >&2
  exit 1
fi

# 2. pyOCD in its own venv.
if [ -x "$VENV/bin/pyocd" ]; then
  echo "pyOCD venv already there: $VENV"
else
  echo "Creating the pyOCD venv in $VENV (downloads pyocd $PYOCD_VERSION)"
  mkdir -p "$SUPPORT"
  python3 -m venv "$VENV"
  "$VENV/bin/python" -m pip install --quiet --disable-pip-version-check "pyocd==$PYOCD_VERSION"
fi

# 3. Packs. A file that is already there with the same content is left alone.
mkdir -p "$PACKS"
put() {
  if [ -f "$2" ] && cmp -s "$1" "$2"; then
    echo "  unchanged: $(basename "$2")"
  else
    cp "$1" "$2.tmp"
    mv "$2.tmp" "$2"
    echo "  installed: $(basename "$2")"
  fi
}

STATUS=0
if [ -n "$F403A" ]; then
  name=$(basename "$F403A" .pack)
  put "$F403A" "$PACKS/$name.pack"
  if "$VENV/bin/python" -I "$HERE/make_pack.py" "$F403A" "$TMP/$name.ram96.pack"; then
    put "$TMP/$name.ram96.pack" "$PACKS/$name.ram96.pack"
  else
    STATUS=1
  fi
else
  echo "AT32F403A skipped: no AT32F403A_407 pack in $SRC"
fi
if [ -n "$F405" ]; then
  put "$F405" "$PACKS/$(basename "$F405")"
else
  echo "AT32F405 skipped: no AT32F402_405 pack in $SRC"
fi

echo "pyocd --version: $("$VENV/bin/pyocd" --version)"
echo "Packs in $PACKS:"
ls -1 "$PACKS"
exit $STATUS
