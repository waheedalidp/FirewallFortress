#!/bin/bash
set -eu
cd hd
python3 art.py
"$FF_ASSEMBLER" -mz -Fo=FFHD.EXE -Fl=HD.LST HD.ASM
mkdir -p ../build/hd
cp FFHD.EXE HD.ART HD.LST ../build/hd/
for emu in dosbox dosbox-x; do
 mkdir -p ../build/hd/$emu
 dir="$(realpath ../build/hd/$emu)"
 cp FFHD.EXE HD.ART "$dir/"
 sed 's/fixed 3000/fixed 20000/' ../tests/$emu.conf > "$dir/test.conf"
 SDL_AUDIODRIVER=dummy timeout 45s xvfb-run -a "$emu" -conf "$dir/test.conf" -c "mount c $dir" -c "c:" -c "FFHD /TEST > RESULT.TXT" -c "echo RETURN >> RESULT.TXT" -c exit
 cat "$dir/RESULT.TXT"
 python3 - "$dir" <<'PY'
from PIL import Image
from pathlib import Path
import sys
p=Path(sys.argv[1])
pal=bytes(min(255,c*4) for c in Path('HD.ART').read_bytes()[:768])
for f in p.glob('*.RAW'):
 b=f.read_bytes()
 print(f,len(b))
 im=Image.frombytes('P',(640,480),b);im.putpalette(pal);im.save(f.with_suffix('.png'))
 assert max(b)<48 and b[79*640]==6 and b[400*640]==6
assert len(list(p.glob('*.RAW')))==5
assert 'HD PASS' in (p/'RESULT.TXT').read_text()
PY
done
timeout 45s xvfb-run -a bash keys.sh
