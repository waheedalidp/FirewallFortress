# 15-phase roadmap

| Phase | Work and acceptance gate |
|---|---|
| 01 | Requirements, architecture, visual plan and repository initialization; review complete |
| 02 | Toolchain and smoke program; build and run under DOS, strict CPU validation |
| 03 | VGA primitives, sprite and text rendering; bounds and display verified |
| 04 | Title/menu/instructions; input and clean exit tested |
| 05 | Board/map, path, cursor and placement validation; edge checks |
| 06 | Enemy pool, spawn/movement; paths and capacities tested |
| 07 | Three core defenses with placement/range/cooldowns; targeting verified |
| 08 | Damage and server collision; HP saturates at zero, removal once |
| 09 | Credits, score, economy; no underflow or duplicate reward |
| 10 | Five progressive waves with three core enemies; wave flow tested |
| 11 | Pause/resume, full restart, Victory/Game Over, clean DOS exit |
| 12 | Optional IDS/Honeypot, Spyware/boss/upgrades only after all core checks |
| 13 | Visual polish; optional sound, animation, high score |
| 14 | Regression, boundaries, 8086 emulator compatibility and demo stability |
| 15 | Final build, packaging, documentation and viva |

Target dates from approved plan: core playable by 4 January 2027, optional enhancements/polish by 11 January, verification 11–15 January and final delivery 17 January. Treat dates as targets; preserve the working core.

Every phase requires a reviewable PR, acceptance evidence and readable documentation. No automatic merge permission is assumed. Build and run only when the required environment is available.
