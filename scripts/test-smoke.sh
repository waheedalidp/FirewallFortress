#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
assembler="${FF_ASSEMBLER:-jwasm}"
unset JWASM
mkdir -p build
"$assembler" -mz -Fo=build/POSITIVE.EXE tests/cpu_positive.asm
if "$assembler" -mz -Fo=build/NEGATIVE.EXE tests/cpu_negative.asm >build/negative.log 2>&1; then
  echo "FAIL: .8086 accepted PUSHA"; exit 1
fi
cat build/negative.log
grep -Eiq 'cpu_negative\.asm.*(A2030|instruction or register not accepted)' build/negative.log
! grep -Eq 'Line too long|Syntax error' build/negative.log
rm -f build/NEGATIVE.EXE
echo "PASS: valid 8086 control assembled, 186+ instruction rejected"

for emulator in dosbox dosbox-x; do
  config="$(pwd)/tests/${emulator}.conf"
  dir="$(pwd)/build/$emulator"
  mkdir -p "$dir"
  cp build/FORTRESS.EXE tests/SMOKE.BAT "$dir/"
  rm -f "$dir/RESULT.TXT" "$dir/result.txt" "$dir/FRAME.RAW" "$dir/frame.raw"
  find "$dir" -maxdepth 1 -iname "*.raw" -delete
  echo "Testing $emulator"
  SDL_AUDIODRIVER=dummy timeout 60s xvfb-run -a "$emulator" -conf "$config" -c "mount c $dir" -c "c:" -c "call SMOKE.BAT" -c "exit"
  result="$(find "$dir" -maxdepth 1 -iname result.txt -print -quit)"
  test -n "$result"
  tr -d '\r' < "$result" | tee "build/${emulator}-result.txt"
  grep -qx FF_SMOKE_OK "build/${emulator}-result.txt"
  grep -qx FF_DOS_RETURN_OK "build/${emulator}-result.txt"
  grep -qx FF_GFX_OK "build/${emulator}-result.txt"
  grep -qx FF_CORE_OK "build/${emulator}-result.txt"
  grep -qx FF_ADV_OK "build/${emulator}-result.txt"
  grep -qx FF_POLISH_OK "build/${emulator}-result.txt"
  grep -qx FF_UX_OK "build/${emulator}-result.txt"
  grep -qx FF_COMBAT_OK "build/${emulator}-result.txt"
  grep -qx FF_CAMPAIGN_OK "build/${emulator}-result.txt"
  grep -qx FF_VISUAL_OK "build/${emulator}-result.txt"
  ! grep -q FAIL "build/${emulator}-result.txt"
  python3 scripts/verify-core-frames.py "$dir" "build/${emulator}"
done
