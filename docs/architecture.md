# Engine design

## Platform and representation
Use 16-bit MASM/TASM-compatible source with .8086, .MODEL SMALL, .STACK, .DATA and .CODE. The executable is a DOS EXE. Initialize DS; VGA frame buffer at A000h via ES. CPU and memory assumptions are verified in Phase 02. Use integer-only math and documented register preservation.

Screen: HUD y=0..15; board y=16..175 (20 columns × 10 rows, 16×16 pixels per cell); selection/controls y=176..199. Grid index = row*20+column only after row/column validation. Pixel offset = y*320+x for validated coordinates. All addresses 0..63999 fit in a word.

## Modules (planned)
- main.asm: entry, initialization, state dispatch, orderly exit.
- graphics.asm: video, pixel/rectangle/bitmap and text rendering; board and HUD.
- input.asm: nonblocking INT 16h, cursor and selection.
- enemies.asm: path, spawn, step, HP and object pool.
- defenses.asm: placement, target selection, cooldown, damage.
- economy.asm: validated purchases and one-time rewards.
- levels.asm: five-wave schedule and progression.
- game_state.asm: pause, reset, victory, Game Over.
- sound.asm/save.asm: optional; never required by the core build.

## Initial design limits (tunable in later phases)
A 200-byte board map with separate path and occupancy flags; ordered path cell array; fixed-size enemy pool (32 records) and defense pool (40 records). Record capacities are proposed, subject to memory/performance measurements. Reuse inactive slots only. Reject new spawns when full or defer them; never overwrite active records. Use cell-based positions/range comparisons; optional interpolation is visual only. Enemy record: active/type, path index, HP, movement counter. Defense record: active/type, cell, cooldown. Define register and data-layout contracts before implementation.

## State machine
TITLE -> MENU -> INSTRUCTIONS (Esc returns) or RESET -> PLAYING.
PLAYING: poll input; Esc -> MENU; P -> PAUSED; otherwise process input and timer-driven updates.
PAUSED: still poll input; no motion, firing, spawning or wave progression; P -> PLAYING with refreshed timing reference; Esc -> MENU.
PLAYING -> GAME_OVER when HP reaches 0; -> VICTORY after final wave is cleared. Final screen: Play Again -> RESET or Menu/Exit.
RESET: restore initial HP, credits, score, wave, cursor, selection, map and both pools; clear cooldowns, spawn counters and timer state.
EXIT: turn speaker off if enabled; INT 10h AX=0003h; INT 21h AH=4Ch.

## Update order
Poll nonblocking input, then on a timer tick: process scheduled spawns, enemy movement, server contacts (remove each reaching enemy), defense targeting and damage, one-time rewards, wave completion, render. HP failure takes priority over victory. If paused, skip all simulation updates. Use elapsed BIOS ticks from INT 1Ah with midnight rollover handling; cap catch-up after long stalls and reset reference on resume.

## Arithmetic and memory invariants
- Before subtraction, compare unsigned damage against HP. If damage >= HP, set HP=0. Otherwise subtract. Apply same rule to enemy HP.
- Compare credits with cost before purchase; only debit on successful placement. No negative balance. Bound the score/credit representation and define saturation before implementation.
- Validate cursor, path index, record indexes and active flags; verify capacity before writes. Compare squared cell distance against squared range using bounded integer values.
- Each removed enemy is accounted for exactly once; no repeated damage/reward.
- Avoid 186+ instructions, including PUSHA/POPA, immediate multi-bit shifts (use CL), and newer addressing forms. Document clobbered registers and preserve callee-owned registers.
