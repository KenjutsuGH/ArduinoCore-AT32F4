#!/usr/bin/env python3
"""Make a copy of Artery's AT32F403A_407 CMSIS pack that lists 96 KB of SRAM.

From the author's STM32duino helper script of the same name, brought into this core (T013).
Called by tools/pyocd_setup.sh.

Older packs (2.0.9) list 224 KB of SRAM (0x38000) for every part, which is the most the part can
be configured for. Out of reset the AT32F403A has 96 KB, and pyOCD puts the flash algorithm and
its stack at the top of the listed RAM (0x20037c80), which does not exist, so the first write
faults. For such a pack the copy changes only the IRAM1 size, 0x38000 to 0x18000, in the .pdsc.
Newer packs (2.2.5) already list 0x18000 and are copied unchanged. Any other pack is refused and
nothing is written. The option bytes (EOPB0) are never changed.

Usage: make_pack.py <original.pack> <output.pack>
"""
import os
import shutil
import sys
import xml.etree.ElementTree as ET
import zipfile

DEVICE = "AT32F403ACGU7"
LISTED_MAX = 0x38000
AT_RESET = 0x18000
OLD = 'size="0x38000"'
NEW = 'size="0x18000"'


class Refused(Exception):
    pass


def iram1_size(pack):
    """The IRAM1 size that applies to DEVICE, or None if the pack does not say."""
    with zipfile.ZipFile(pack) as z:
        for name in z.namelist():
            if not name.endswith(".pdsc"):
                continue
            root = ET.fromstring(z.read(name))
            parents = {child: parent for parent in root.iter() for child in parent}
            for node in root.iter():
                if node.tag not in ("device", "variant"):
                    continue
                # Artery writes the device name with a leading "-".
                if (node.get("Dvariant") or node.get("Dname") or "").lstrip("-") != DEVICE:
                    continue
                # A memory line on the device wins over one on its family.
                while node is not None:
                    for memory in node.findall("memory"):
                        if "IRAM1" in (memory.get("id"), memory.get("name")):
                            return int(memory.get("size"), 0)
                    node = parents.get(node)
    return None


def patch(src, dst):
    with zipfile.ZipFile(src) as zin, zipfile.ZipFile(dst, "w", zipfile.ZIP_DEFLATED) as zout:
        for info in zin.infolist():
            data = zin.read(info.filename)
            if info.filename.endswith(".pdsc"):
                lines = data.decode("utf-8").split("\n")
                lines = [l.replace(OLD, NEW) if 'id="IRAM1"' in l else l for l in lines]
                data = "\n".join(lines).encode("utf-8")
            zout.writestr(info, data)


def make(src, dst):
    size = iram1_size(src)
    if size is None:
        raise Refused("no %s entry with an IRAM1 line; is this the AT32F403A_407 pack?" % DEVICE)
    if size not in (LISTED_MAX, AT_RESET):
        raise Refused("IRAM1 for %s is 0x%x, expected 0x38000 or 0x18000" % (DEVICE, size))
    tmp = dst + ".tmp"
    try:
        if size == AT_RESET:
            shutil.copyfile(src, tmp)
            note = "IRAM1 is already 0x18000, copied unchanged"
        else:
            patch(src, tmp)
            if iram1_size(tmp) != AT_RESET:
                raise Refused("the IRAM1 line of %s could not be changed to 0x18000" % DEVICE)
            note = "IRAM1 changed from 0x38000 to 0x18000"
        os.replace(tmp, dst)
    finally:
        if os.path.exists(tmp):
            os.remove(tmp)
    return note


def main():
    if len(sys.argv) != 3:
        print(__doc__)
        return 2
    src, dst = sys.argv[1], sys.argv[2]
    try:
        note = make(src, dst)
    except (Refused, OSError, ValueError, TypeError, zipfile.BadZipFile, ET.ParseError) as e:
        print("error: %s not used: %s" % (os.path.basename(src), e), file=sys.stderr)
        return 1
    print("%s: %s" % (os.path.basename(src), note))
    return 0


if __name__ == "__main__":
    sys.exit(main())
