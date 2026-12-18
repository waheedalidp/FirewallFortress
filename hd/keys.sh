#!/bin/bash
# Standalone keyboard test on an isolated display.
set -eu
dir="$(realpath ../build/hd/dosbox)"
SDL_AUDIODRIVER=dummy dosbox -conf "$dir/test.conf" -c "mount c $dir" -c "c:" -c "FFHD" -c "echo OK > KEYS.TXT" -c exit >"$dir/keys.log" 2>&1 &
pid=$!
trap 'kill "$pid" 2>/dev/null || true' EXIT
wid="$(timeout 15s xdotool search --sync --onlyvisible --name 'DOSBox' | head -1)"
xdotool windowfocus --sync "$wid"
sleep 3
shot(){ sleep 1; import -window "$wid" "$dir/$1.png"; }
shot initial
xdotool key --delay 180 2 Return Right Right 3 Return
shot placed
xdotool key space
shot live
xdotool key p
shot paused
shot still
xdotool key p
shot resumed
xdotool key r
shot restart
xdotool key Escape
wait "$pid"
grep -q OK "$dir/KEYS.TXT"
python3 - "$dir" <<'PY'
from PIL import Image,ImageChops
from pathlib import Path
import sys
p=Path(sys.argv[1])
def img(n):return Image.open(p/(n+'.png')).convert('RGB').resize((640,480))
def changed(a,b,box):
 return sum(a!=b for a,b in zip(img(a).crop(box).getdata(),img(b).crop(box).getdata()))
assert changed('initial','placed',(160,144,192,176))>100
assert changed('initial','placed',(224,144,256,176))>100
assert changed('live','paused',(340,26,470,45))>50
assert changed('paused','still',(0,80,640,400))==0
assert changed('paused','resumed',(0,80,640,400))>100
assert changed('initial','restart',(0,0,640,480))==0
print('HD KEY PASS: placement, movement, launch, freeze, resume, restart, exit')
PY
