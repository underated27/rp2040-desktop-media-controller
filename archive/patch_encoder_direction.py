#!/usr/bin/env python3
"""Apply the direction setting to the checked-in, already-built RP2040 binary.

The original build toolchain is not present on this computer. This patch is
intentionally restricted to the exact known binary and two Thumb instructions.
The fifth argument (invert_direction) is passed on the stack. The original
instructions set r3=0, store it to that stack slot, then add 4 to r3 for the
fourth argument (transitions_per_detent). To set invert_direction=1 while
keeping transitions_per_detent=4, change the first instruction to `movs r3,#1`
and the last to `movs r3,#4`. If the input changes, stop rather than guess.
"""

from hashlib import sha256
from pathlib import Path

SOURCE_SHA256 = "b5fd1279e47a1bf69cefb268fd8f3794af3ebca62d47d11410d2ebe35768d0f8"
OFFSET = 0x368  # flash address 0x10000368
OLD = bytes.fromhex("00 23 00 93 04 33")
NEW = bytes.fromhex("01 23 00 93 04 23")

build_dir = Path(__file__).resolve().parent
source = build_dir / "desktop_media_controller-original.bin"
output = build_dir / "desktop_media_controller_v2.bin"
data = bytearray(source.read_bytes())
if sha256(data).hexdigest() != SOURCE_SHA256 or data[OFFSET:OFFSET + len(OLD)] != OLD:
    raise SystemExit("Refusing to patch: the original binary does not match the verified build")
data[OFFSET:OFFSET + len(OLD)] = NEW
output.write_bytes(data)
print(f"Wrote {output}; inverted direction while retaining four transitions per detent")
