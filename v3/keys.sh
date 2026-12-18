#!/bin/bash
set -eu
dir="$(realpath ../build/v3/dosbox)"
SDL_AUDIODRIVER=dummy dosbox -conf "$dir/test.conf" -c "mount c $dir" -c "c:" -c "FORTRESS" -c "echo OK > KEYS.TXT" -c exit >"$dir/keys.log" 2>&1 &
pid=$!
trap 'kill "$pid" 2>/dev/null || true' EXIT
wid="$(timeout 15s xdotool search --sync --onlyvisible --name 'DOSBox' | head -1)"
xdotool windowfocus --sync "$wid"
sleep 3
shot(){ sleep 1; import -window "$wid" "$dir/$1.png"; }
key(){ xdotool key --delay 180 "$@"; }
shot title
key Return w a h e e d space a l i
shot player
key Return
sleep 2
shot initial
key 2 Return
shot placed
key r
shot confirm
key y
shot sold
key Return Right Right Return space
shot live
key p
shot paused
shot still
key p
shot resumed
key Escape
shot menu
key Escape
wait "$pid"
grep -q OK "$dir/KEYS.TXT"
python3 - "$dir" <<'PY'
from PIL import Image
from pathlib import Path
import sys
p=Path(sys.argv[1])
def img(n):return Image.open(p/(n+'.png')).convert('RGB').resize((640,480))
def changed(a,b,box):
 return sum(a!=b for a,b in zip(img(a).crop(box).getdata(),img(b).crop(box).getdata()))
tile=(160,144,192,176)
assert changed('initial','placed',tile)>100
assert changed('initial','sold',tile)==0
assert changed('live','paused',(160,196,480,249))>100
assert changed('paused','still',(0,80,640,400))==0
assert changed('paused','resumed',(0,80,640,400))>100
assert changed('title','menu',(0,0,640,345))==0
print('FF3 KEY PASS: name placement sale launch freeze resume menu exit')
PY
