"""Validate real emulator captures of each state and export 3x PNGs."""
from pathlib import Path
import re, struct, sys, zlib
directory, prefix = Path(sys.argv[1]),sys.argv[2]
source=Path("assets/palette.inc").read_text()
values=[int(n) for row in source.splitlines() if re.search(r"\bDB\b",row) for n in re.findall(r"\d+",row.split("DB",1)[1])]
assert len(values)==66
palette=[bytes(round(c*255/63) for c in values[i:i+3]) for i in range(0,len(values),3)]
def chunk(tag,data):
    return struct.pack(">I",len(data))+tag+data+struct.pack(">I",zlib.crc32(tag+data)&0xffffffff)
landmarks={
  "TITLE": [(0,0,6),(160,10,5),(73,76,4)],
  "HELP": [(0,0,4),(0,178,4)],
  "FRAME": [(0,0,4),(0,15,6),(0,32,18),(305,65,18),(0,176,6)],
  "PAUSE": [(78,77,6),(79,78,4)],
  "LOSE": [(7,10,10),(15,32,18)],
  "WIN": [(7,10,9),(15,32,18)],
  "ADV": [(257,178,11),(195,180,1)],
  "BOSS": [(1,178,11),(85,17,15)],
  "PULSE": [(0,15,6)],
  "PREP": [(16,16,9),(11,43,11),(0,176,6)],
  "BLOCK": [(0,32,10),(0,176,6)],
  "SHOT": [(28,36,12),(0,176,6)],
  "GATE": [(23,34,12),(23,45,12),(0,176,6)],
  "LASER": [(40,30,9),(0,176,6)],
  "TRACER": [(56,32,6),(0,176,6)],
  "VISUAL": [(34,32,9),(38,32,9),(39,32,15),(45,32,15)],
  "REWARD": [(34,25,9),(0,176,6)],
  "CONFIG": [(0,0,6)], "ENCYC": [(0,0,6)], "RANKS": [(0,0,6)], "BANNER": [(0,70,6),(0,126,6)], "ROUTES": [(0,80,2),(0,160,2)], "INSPECT": [(70,65,4)]
}
seen=set()
for name,points in landmarks.items():
    p=next((x for x in directory.iterdir() if x.name.upper()==name+".RAW"),None)
    assert p is not None,name
    data=p.read_bytes()
    assert len(data)==64000 and max(data)<len(palette),name
    assert data not in seen, "identical screen "+name
    seen.add(data)
    for x,y,color in points:
        assert data[y*320+x]==color,(name,x,y,color,data[y*320+x])
    raw=b"".join((b"\x00"+b"".join(palette[c]*3 for c in data[i:i+320]))*3 for i in range(0,64000,320))
    png=b"\x89PNG\r\n\x1a\n"+chunk(b"IHDR",struct.pack(">IIBBBBB",960,600,8,2,0,0,0))+chunk(b"IDAT",zlib.compress(raw))+chunk(b"IEND",b"")
    Path(prefix+"-"+name.lower()+".png").write_bytes(png)
    print("PASS: actual VGA state",name)
