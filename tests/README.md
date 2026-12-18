# Acceptance tests (planned)

No game executable exists yet. These are acceptance tests, not passing results. Record expected, actual, environment and status for each test after implementation.

| Test | Input/condition | Expected |
|---|---|---|
| T01 Build | .8086-enabled assembly/link | EXE generated without newer CPU instructions |
| T02 Controls | arrows/WASD, 1–3, Enter, P, Esc | expected actions; no out-of-board cursor |
| T03 Placement | occupied, path, server, insufficient credits | reject without debiting credits |
| T04 Bounds | full enemy/defense pools, last path cell | no out-of-bounds write |
| T05 Damage | server HP=5, damage=10; equal damage; zero | clamp to zero; no unsigned wrap |
| T06 One-time accounting | enemy reaches server or is defeated | single HP change or reward; object removed |
| T07 Timing | slow frame, paused interval, timer rollover | stable timing; no unexpected catch-up |
| T08 Pause | P mid-wave, wait, then P | HUD/objects freeze; resume without jump |
| T09 Esc | gameplay and paused state | returns to menu |
| T10 Restart | after changed credits/score/HP, wave and pools | initial values and empty pools restored |
| T11 End states | zero HP; final wave cleared | correct loss/victory and final score |
| T12 Exit | exit from menu/final screen | text mode restored; speaker silent if used |
| T13 CPU | plain DOSBox and verified 8086 emulator | identical core gameplay behavior |
| T14 Visual | title, gameplay, paused, end state at 320×200 | clear, legible, correct HP/score |
| T15 Regression | multiple waves, repeat restarts | stable play with no hangs or crashes |

Optional tests: disabled slots, special enemy behavior, upgrades, speaker cleanup and high score persistence only if respective enhancements ship.

## Phase 02 smoke automation
`scripts/test-smoke.sh` exercises the `.8086` positive and negative controls, VGA check and clean DOS return in two emulators. These are smoke checks for T01 and part of T12/T13, not complete gameplay acceptance. Full T01/T12/T13 are repeated for the final game.

## Phase 03 graphics checks
The executable tests corner pixels, rejected coordinates, rectangle clipping, zero-size shapes, transparent sprites and bitmap text. /TEST exports the actual VGA buffer; the host checks specific pixels and produces a PNG for each emulator. See docs/graphics.md. Automated evidence is pending until workflow passes.

## Phases 04–11 core integration
The `/TEST` route runs deterministic integration assertions and a full five-wave playthrough using actual state logic/purchases. Six distinct VGA state exports are validated by host landmarks. CI success is required. Interactive human demo and sustained performance remain final QA items.

## Phase 12 advanced integration
`/TEST` additionally checks hidden enemy exclusion/reveal, range/damage upgrade, duplicate upgrade rejection, Honeypot delay without damage, final boss generation and complete legal Enhanced victory. Native ADV and BOSS screen exports are checked alongside the six Core screens. The run must emit FF_ADV_OK for both emulators.
