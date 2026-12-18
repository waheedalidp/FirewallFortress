#!/usr/bin/env bash
# Run inside a dedicated Xvfb display. Drive the actual DOSBox keyboard path.
set -euo pipefail
cd "$(dirname "$0")/.."
dir="$(pwd)/build/keyboard"
mkdir -p "$dir"
cp build/FORTRESS.EXE "$dir/"
rm -f "$dir"/{LIVE.TXT,live.txt,RETURN.TXT,return.txt}
SDL_AUDIODRIVER=dummy dosbox -conf "$(pwd)/tests/dosbox.conf" -c "mount c $dir" -c "c:" -c "FORTRESS.EXE > LIVE.TXT" -c "echo FF_KEYBOARD_RETURN_OK > RETURN.TXT" -c "exit" >"$dir/emulator.log" 2>&1 &
pid=$!
trap 'kill "$pid" 2>/dev/null || true' EXIT
wid="$(timeout 20s xdotool search --sync --onlyvisible --name 'DOSBox' | head -1)"
xdotool windowfocus --sync "$wid"
sleep 3
capture(){ import -window "$wid" "$dir/$1.png"; }
key(){ xdotool key --clearmodifiers "$@"; sleep 2; }
capture title
key Down Return
capture help
key Escape Return
key W A H E E D space A L I
capture fullname
key Return
key 2 Return
capture prep
key r
capture sell
key y
capture sold
key Return
key space
capture game
key p
capture pause
key p
capture resume
key Escape
capture menu
key Escape
for i in {1..20}; do
  if ! kill -0 "$pid" 2>/dev/null; then break; fi
  sleep 1
done
wait "$pid"
result="$(find "$dir" -iname LIVE.TXT -print -quit)"
returned="$(find "$dir" -iname RETURN.TXT -print -quit)"
grep -q 'Firewall Fortress closed.' "$result"
grep -q FF_KEYBOARD_RETURN_OK "$returned"
python3 - "$dir" <<'PY'
from pathlib import Path
from PIL import Image
import sys
d=Path(sys.argv[1])
names=['title','help','prep','game','pause','resume','menu']
# Model 13h may be stretched with aspect correction, so normalize.
ims={n:Image.open(d/f'{n}.png').convert('RGB').resize((320,200),Image.Resampling.NEAREST) for n in names}
# Compare actual snapshots for meaningful state changes, not timestamp metadata.
for a,b in [('title','help'),('help','game'),('game','pause'),('pause','resume'),('resume','menu')]:
    delta=sum(x!=y for x,y in zip(ims[a].getdata(),ims[b].getdata()))
    assert delta>1000,(a,b,delta)
assert ims['prep'].crop((195,0,225,15)).tobytes()!=ims['game'].crop((195,0,225,15)).tobytes(), 'Space did not change BUILD to LIVE'
# Menu title restored: its top and logo region must match initial menu.
assert ims['title'].crop((0,0,320,80)).tobytes()==ims['menu'].crop((0,0,320,80)).tobytes()
print('PASS: actual BIOS keyboard navigation, gameplay, pause/resume, menu and DOS return')
PY
