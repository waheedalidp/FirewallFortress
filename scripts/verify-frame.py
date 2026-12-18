"""Verify actual emulator VGA frame and export a nearest-neighbor 3x PNG."""
from pathlib import Path
import re, struct, sys, zlib
frame = Path(sys.argv[1]).read_bytes()
assert len(frame) == 64000, f"expected 320x200, got {len(frame)}"
assert max(frame) < 16, "unexpected palette index"
def px(x, y):
    return frame[y * 320 + x]
# Fixed visual layout landmarks in the real video buffer.
for x,y,expected in [(0,0,4),(0,15,6),(10,34,2),(100,60,2),
    (200,31,0),(145,81,11),(158,94,11),(300,59,9),
    (120,4,9),(0,176,6),(3,179,1),(54,68,6),(55,68,6)]:
    assert px(x,y)==expected, (x,y,expected,px(x,y))
assert len(set(frame)) >= 9, "palette or basic rendering failed"
source = Path("assets/palette.inc").read_text()
values = [int(n) for row in source.splitlines() if re.search(r"\bDB\b",row)
          for n in re.findall(r"\d+", row.split("DB",1)[1])]
assert len(values) == 48
palette = [bytes(round(c*255/63) for c in values[i:i+3]) for i in range(0,48,3)]
raw = b"".join((b"\x00"+b"".join(palette[c]*3 for c in frame[i:i+320]))*3
               for i in range(0,len(frame),320))
def chunk(tag, data):
    return struct.pack(">I",len(data))+tag+data+struct.pack(">I",zlib.crc32(tag+data)&0xffffffff)
png=b"\x89PNG\r\n\x1a\n"+chunk(b"IHDR",struct.pack(">IIBBBBB",960,600,8,2,0,0,0))+chunk(b"IDAT",zlib.compress(raw))+chunk(b"IEND",b"")
Path(sys.argv[2]).write_bytes(png)
print("PASS: real VGA frame and landmark checks, 320x200 -> 960x600 PNG")
