#!/bin/bash
set -eu
cd v3
for i in 0 1 2 3; do python3 art.py "$i"; done
"$FF_ASSEMBLER" -mz -Fo=FORTRESS.EXE -Fl=V3.LST FORTRESS.ASM
mkdir -p ../build/v3
cp FORTRESS.EXE MAP*.ART MENU.ART V3.LST ../build/v3/
for emu in dosbox dosbox-x; do
 mkdir -p ../build/v3/$emu
 dir="$(realpath ../build/v3/$emu)"
 cp FORTRESS.EXE MAP*.ART MENU.ART "$dir/"
 sed 's/fixed 3000/fixed 20000/' ../tests/$emu.conf > "$dir/test.conf"
 SDL_AUDIODRIVER=dummy timeout 45s xvfb-run -a "$emu" -conf "$dir/test.conf" -c "mount c $dir" -c "c:" -c "FORTRESS /TEST > RESULT.TXT" -c "echo RETURN >> RESULT.TXT" -c exit
 cat "$dir/RESULT.TXT"
 python3 - "$dir" <<'PY'
from PIL import Image
from pathlib import Path
import sys
p=Path(sys.argv[1])
pal=bytes(min(255,c*4) for c in Path("MAP0.ART").read_bytes()[:768])
for f in p.glob('*.RAW'):
 b=f.read_bytes()
 print(f,len(b))
 im=Image.frombytes('P',(640,480),b);im.putpalette(pal);im.save(f.with_suffix('.png'))
 assert max(b)<48 and len(b)==307200
assert len(list(p.glob('*.RAW')))==11
def crop(name,box):return Image.open(p/(name+".png")).crop(box).tobytes()
assert crop("OPEN",(220,54,290,78))==crop("CLEAN",(220,54,290,78))
assert crop("OPEN",(294,413,372,444))==b"".join(Path("MAP0.ART").read_bytes()[768+640*y+294:768+640*y+372] for y in range(413,444))
assert crop("OPEN",(294,413,372,444))!=crop("GAME",(294,413,372,444))
assert 'FF3 PASS' in (p/'RESULT.TXT').read_text()
PY
done
timeout 60s xvfb-run -a bash keys.sh
