# Firewall Fortress

**Defend. Detect. Survive.**

An original cybersecurity-themed tower-defense mini-game for Air University Karachi's COAL Lab (CS 226L). The gameplay is a fictional simulation: no network connections, malware or security tooling are part of the game.

## Target
- Intel 8086-compatible 16-bit assembly, DOS real mode, VGA Mode 13h (320×200, 256 colors).
- Three core defenses: Firewall, Antivirus, IPS; three core enemy types: Virus, Worm, Trojan.
- Five progressive waves, keyboard placement cursor, score, credits, server HP, pause/resume, victory, Game Over, restart and clean exit.
- Enhanced mode: IDS, Honeypot, Spyware, Ransomware boss and one upgrade per tower. Nonblocking PC speaker cues (M toggles), animated route, separate saved high scores for Core and Enhanced modes.

## Status
Version 1.1 — Core and Enhanced modes. E toggles mode at the title menu, M toggles sound. Place towers during BUILD time and press Space to launch each wave. FORTRESS.EXE starts the game menu. /TEST exercises both five-wave playthroughs, persistence, speaker control and captures nine real VGA screens. CI also drives actual keyboard navigation in DOSBox. Build status is determined by CI. Do not substitute Irvine32 or a high-level engine.

## Repository
| Location | Purpose |
|---|---|
| [src/](src/README.md) | Assembly implementation |
| [include/](include/README.md) | Shared constants, records and procedure contracts |
| [assets/](assets/README.md) | Original VGA pixel graphics and maps |
| [scripts/](scripts/README.md) | Build/run entry points |
| [tests/](tests/README.md) | Functional and compatibility acceptance checks |
| [docs/](docs/requirements.md) | Requirements, architecture, graphics and roadmap |

Read [requirements](docs/requirements.md), [architecture](docs/architecture.md), [visual design](docs/visual-design.md), [roadmap](docs/roadmap.md), [toolchain](docs/toolchain.md) and the [acceptance checklist](tests/README.md).

Development milestones are integrated through tested PRs. Optional features must never block the core release.

## Final delivery
See [user guide](docs/final/user-guide.md), [report](docs/final/report.md), [demo guide](docs/final/demo.md), [viva guide](docs/final/viva.md) and [verification](docs/final/verification.md). Download the executable and evidence from the successful Actions artifact. Group members must enter their own names and roll numbers before submission. Do not distribute the toolchain.

V1.1 uses a separate RAM frame buffer; at very low emulator cycles increase DOSBox speed for smoother presentation (the simulation still uses BIOS ticks).

## v1.3 circuit-board visuals
Original 12x12 pixel sprites, beveled directional road, cached circuitry, true fractional health bars, interpolated enemy motion, moving tracer patterns, placement highlights, credit pops and selected range outline. Normal combat and wave balance remain unchanged.

Press D at the title to choose Normal (300 credits), Easy (450) or Hard (225). Only Normal records a best score. Use Space to launch waves at your own pace.

IPS has an aimed muzzle and a bright moving shot highlight; damage resolution remains deterministic at fire time.

## v2.0 campaign and competition
Five waves share a reserved network map with second and third entrances activating
in waves 2 and 4. Core and Enhanced remain separate; defenses progressively
unlock. Normal/Easy/Hard affect starting credits, HP and movement cadence.
The Enhanced boss has 500 normal HP, armor and one reinforcement event.
Match rating uses the fixed score/time/HP benchmarks listed in START_HERE.txt.
The six local leaderboards save the best five successful runs by rating,
score, time and HP. Failure is F and does not enter the victory board.
Name entry, configuration, encyclopedia, tower inspection, settings and
full end-game results are implemented in Assembly. The BIOS clock is
used for timing (18.2 Hz), excluding pause. No online service or real malware.
