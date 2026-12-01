#!/usr/bin/env python3
"""
bin2uf2.py - Converts a raw RP2040 binary file (.bin) to UF2 format (.uf2)
Compatible with Raspberry Pi Pico bootloader.
RP2040 Flash base address: 0x10000000
RP2040 Family ID: 0xe48bff56
"""

import sys
import struct

UF2_MAGIC_START0 = 0x0A324655
UF2_MAGIC_START1 = 0x9E5D5157
UF2_FLAG_FAMILYID = 0x00002000
UF2_FAMILY_RP2040 = 0xe48bff56
UF2_MAGIC_END = 0x0AB16F30
RP2040_FLASH_BASE = 0x10000000
PAYLOAD_SIZE = 256

def convert_bin_to_uf2(bin_path, uf2_path, base_addr=RP2040_FLASH_BASE):
    with open(bin_path, 'rb') as f:
        bin_data = f.read()

    num_blocks = (len(bin_data) + PAYLOAD_SIZE - 1) // PAYLOAD_SIZE
    if num_blocks == 0:
        num_blocks = 1

    with open(uf2_path, 'wb') as f:
        for block_no in range(num_blocks):
            ptr = block_no * PAYLOAD_SIZE
            chunk = bin_data[ptr : ptr + PAYLOAD_SIZE]
            if len(chunk) < PAYLOAD_SIZE:
                chunk += b'\x00' * (PAYLOAD_SIZE - len(chunk))

            target_addr = base_addr + (block_no * PAYLOAD_SIZE)

            header = struct.pack(
                '<IIIIIIII',
                UF2_MAGIC_START0,
                UF2_MAGIC_START1,
                UF2_FLAG_FAMILYID,
                target_addr,
                PAYLOAD_SIZE,
                block_no,
                num_blocks,
                UF2_FAMILY_RP2040
            )

            padding = b'\x00' * (512 - 32 - PAYLOAD_SIZE - 4)
            footer = struct.pack('<I', UF2_MAGIC_END)

            block = header + chunk + padding + footer
            assert len(block) == 512
            f.write(block)

    print(f"Successfully converted {bin_path} ({len(bin_data)} bytes, {num_blocks} blocks) -> {uf2_path}")

if __name__ == '__main__':
    if len(sys.argv) < 3:
        print("Usage: bin2uf2.py <input.bin> <output.uf2>")
        sys.exit(1)
    convert_bin_to_uf2(sys.argv[1], sys.argv[2])
