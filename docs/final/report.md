# Firewall Fortress
Air University Karachi — National Cyber Security Academy  
Computer Organization and Assembly Language (CS 226L)  
Group members / roll numbers: ____________________ / ____________________ / ____________________  
Instructor: ____________________
## Introduction
Firewall Fortress is an original offline tower-defense mini game developed in Intel 8086 assembly using real-mode DOS and VGA Mode 13h. The player strategically places virtual defenses around a fixed route to protect a fictional server from five waves of enemy tokens. No real malware, networking or security tools are used.
## Key features
The 320×200 display contains a 20×10 grid, keyboard cursor, HUD, route, sprites and defense selection. Core mode features Firewall, Antivirus, IPS and Virus, Worm, Trojan; Enhanced mode adds IDS, Honeypot, Spyware, final-wave boss and one upgrade per placed tower. The game includes title, help, score, credits, HP, waves, pause, victory, loss, restart, clean DOS exit, animated path, optional PC speaker cues and per-mode persisted best scores.
## System design
The input dispatcher selects state-specific actions. Parallel fixed-size memory arrays hold board, tower and enemy records. Tower placement checks bounds, occupancy, cost and free record capacity before subtracting credits. The path is an array of cell offsets. Each update spawns if due, advances enemies, clamps damage at zero HP, performs range-squared targeting and cooldown, awards once for a destroyed enemy, then checks wave completion. All simulation freezes when paused. Restart clears the entire contiguous game-state region and reconstructs the path.
## COAL concepts
Registers hold arguments and indexes; procedures and the stack organize modules; arrays demonstrate based/indexed memory addressing; CMP/Jcc and loops implement rules; MUL/DIV convert coordinates and format decimal values; shifts index word arrays and scale ranges; BIOS INT 10h initializes/restores video, INT 16h polls keys and INT 1Ah supplies time. DOS INT 21h handles file operations and return. Direct VGA memory at A000h and I/O ports 42h/43h/61h demonstrate low-level hardware interfaces. All runtime gameplay is assembly.
## Flowchart
See flowchart.mmd (also included as a rendered diagram in the delivery). Title → poll keys → start/reset → gameplay → poll input and check pause/menu → timed simulation → spawn/move/attack → HP zero? loss : all five waves cleared? victory : continue. End state offers restart, menu or DOS exit. Every exit disables speaker and restores text mode before INT 21h.
## Applications
Embedded systems, firmware, device drivers, game rendering, state machines, memory-constrained applications and real-time scheduling use related concepts. The cybersecurity terminology is educational analogy only.
## Deliverables and verification
Commented assembly, DOS executable, listing, build instructions, screenshots, tests, short report, presentation and viva guide. See the accompanying CI evidence for actual results rather than assuming all checks passed. JWasm is MASM-compatible; the university's exact MASM/TASM installation requires an instructor-machine verification before submission.

V1.1 gameplay update: offscreen frame composition, bounded retrace synchronization, planning mode before every wave, Space start, range preview, placement feedback and actual attack markers. The five-tick simulation remains independent of DOSBox CPU speed.

v1.2 combat implements directional gates on the road, actual crossing delay and a Bresenham line routine writing only to the offscreen buffer. Antivirus bonus damage differentiates defenses; green beam and cyan tracers visualize actual resolved targets.
