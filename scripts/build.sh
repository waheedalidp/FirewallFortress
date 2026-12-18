#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
mkdir -p build
assembler="${FF_ASSEMBLER:-jwasm}"
unset JWASM
"$assembler" -mz -Fo=build/FORTRESS.EXE -Fl=build/FORTRESS.LST src/main.asm
test -s build/FORTRESS.EXE
python3 - <<'PY'
from pathlib import Path
import struct
d=Path("build/FORTRESS.EXE").read_bytes()
assert d[:2]==b"MZ", "Expected DOS MZ executable"
last,pages,relocs,header_paras=struct.unpack_from("<4H",d,2)
assert pages>0 and (pages-1)*512+(last or 512)==len(d), "Invalid MZ file length"
assert header_paras*16<len(d), "Invalid MZ header"
print(f"Verified MZ header: {len(d)} bytes, {relocs} relocation(s)")
PY
