"""Writes the decrypted, decompressed guest image of game/default.xex (basic or LZX compression) to out/image/default_image.bin,
with Any360's XEX reader (tools/title_metadata.py of the Any360 checkout): what tools/find-missing-functions.py reads.

  python -I tools/dump_image.py [--any360 F:/Any360/any360] [xex] [out]
"""
import argparse
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('xex', nargs='?', default=str(ROOT / 'game' / 'default.xex'))
    parser.add_argument('out', nargs='?', default=str(ROOT / 'out' / 'image' / 'default_image.bin'))
    parser.add_argument('--any360', default='F:/Any360/any360')
    args = parser.parse_args()
    sys.path.insert(0, str(Path(args.any360) / 'tools'))
    import title_metadata as tm  # noqa: E402

    data = Path(args.xex).read_bytes()
    xex = tm.Xex(data)
    security = struct.unpack_from('>I', data, 0x10)[0]
    image_size = struct.unpack_from('>I', data, security + 4)[0]
    # Basic compression: the runs end before the image does, the rest is zeros. Normal (LZX) compression, as this
    # disc's default.xex: no runs, the whole image is decoded.
    covered = min(image_size, max(at + size for at, size, _ in xex.runs)) if xex.runs else image_size
    image = xex.read(xex.load_address, covered) + bytes(image_size - covered)
    out = Path(args.out)
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_bytes(image)
    print(f'0x{xex.load_address:08X} 0x{image_size:X} {out}')
    return 0


if __name__ == '__main__':
    sys.exit(main())
