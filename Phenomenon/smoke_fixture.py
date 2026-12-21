#!/usr/bin/env python3
"""Generate a tiny deterministic test plate and validate the packaged render outputs."""
# SPDX-License-Identifier: GPL-2.0-or-later
import argparse
import pathlib
import struct
import zlib

SIZE = 16

def png_chunk(kind, data):
    return struct.pack(">I", len(data)) + kind + data + struct.pack(">I", zlib.crc32(kind + data) & 0xffffffff)

def generate(directory):
    directory.mkdir(parents=True, exist_ok=True)
    # RGBA 16 x 16 with a deterministic, nonconstant pattern.
    raw = b"".join(b"\x00" + bytes(v for x in range(SIZE) for v in (x * 16, y * 16, 96, 255))
                   for y in range(SIZE))
    image = b"\x89PNG\r\n\x1a\n" + png_chunk(b"IHDR", struct.pack(">IIBBBBB", SIZE, SIZE, 8, 6, 0, 0, 0))
    image += png_chunk(b"IDAT", zlib.compress(raw)) + png_chunk(b"IEND", b"")
    (directory / "plate.png").write_bytes(image)

def validate(directory):
    png = (directory / "render.png").read_bytes()
    if len(png) < 33 or not png.startswith(b"\x89PNG\r\n\x1a\n") or png[12:16] != b"IHDR":
        raise ValueError("Render is not a valid PNG header")
    if struct.unpack(">II", png[16:24]) != (SIZE, SIZE):
        raise ValueError("PNG render dimensions differ from source")
    exr = (directory / "render.exr").read_bytes()
    if len(exr) < 64 or not exr.startswith(b"\x76\x2f\x31\x01"):
        raise ValueError("EXR render is missing or invalid")
    print("PNG dimensions and EXR header passed (not a pixel-accuracy test).")

def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("action", choices=("generate", "validate"))
    parser.add_argument("directory", type=pathlib.Path)
    args = parser.parse_args()
    (generate if args.action == "generate" else validate)(args.directory)

if __name__ == "__main__":
    main()
