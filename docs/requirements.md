# Requirements baseline

The registered proposal is the core contract. The game is a fictional offline simulation. Core requirements are planned targets, not completed functionality.

| ID | Required behavior | Verification |
|---|---|---|
| FF-01 | Start/title, instructions and exit menu | Keyboard navigate each option |
| FF-02 | 320×200 VGA display, bordered 20×10 cell board, status and selection bars | Inspect DOSBox output |
| FF-03 | Arrow keys/WASD move cursor; 1–3 select; Enter places; P toggles pause; Esc returns to menu | Test all keys and boundaries |
| FF-04 | Firewall, Antivirus and IPS; distinct behavior, cost, range and cooldown | Deploy and observe each type |
| FF-05 | Virus, Worm and Trojan follow a fixed path | Observe path, speed and HP |
| FF-06 | Reject blocked, occupied and unaffordable placements; credits remain nonnegative | Controlled invalid placement tests |
| FF-07 | Automatic targeting and damage; destroyed enemies removed once; score and credits awarded once | Test target, cooldown and repeat update |
| FF-08 | Server HP decreases once per reaching enemy; clamp at zero | HP=5 and damage=10 must yield HP=0 |
| FF-09 | Five waves with increasing challenge; victory only when final wave is cleared | Test each wave and final state |
| FF-10 | HUD shows score, credits, server HP and wave | Inspect during play and on final screen |
| FF-11 | Pause freezes simulation but polls input; resume resets timing reference; Esc menu from gameplay and pause | Pause mid-wave, wait and resume |
| FF-12 | Game Over and Victory show final score; restart fully resets state | Compare restart against fresh start |
| FF-13 | Restore text mode 03h before DOS exit, switch off speaker if used | Confirm text mode and silent exit |
| FF-14 | Real-mode 8086 instructions only; all gameplay written in 16-bit assembly | Assemble with .8086 and exercise CPU-specific emulator |
| FF-15 | Modular procedures, stack, indexed arrays, loops, jumps, arithmetic, interrupts and documentation | Review source and explain at viva |

## Enhancements (optional, after core acceptance)
IDS, Honeypot, Spyware, final-wave Ransomware boss, upgrades, animations, PC speaker audio and saved high score. Slots 4 and 5 remain disabled or absent until implemented. A failed optional feature must be removed/disabled rather than jeopardize the core.

## Delivery
Commented assembly source (with group member header), FORTRESS.EXE, DOSBox launch instructions, project report, screenshots, presentation and viva guide. Names and roll numbers will be supplied by the group; do not invent them. No third-party copyrighted game assets or bundled proprietary toolchain without permission.
