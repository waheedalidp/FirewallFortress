# Firewall Fortress

**Defend. Detect. Survive.**

An original cybersecurity-themed tower-defense mini-game for Air University Karachi's COAL Lab (CS 226L). The gameplay is a fictional simulation: no network connections, malware or security tooling are part of the game.

## Target
- Intel 8086-compatible 16-bit assembly, DOS real mode, VGA Mode 13h (320×200, 256 colors).
- Three core defenses: Firewall, Antivirus, IPS; three core enemy types: Virus, Worm, Trojan.
- Five progressive waves, keyboard placement cursor, score, credits, server HP, pause/resume, victory, Game Over, restart and clean exit.
- Enhanced mode: IDS, Honeypot, Spyware, Ransomware boss and one upgrade per tower. Planned for later only: sound, animations, persistent high score.

## Status
Phase 12 — playable Core and Enhanced modes. E toggles mode at the title menu. FORTRESS.EXE starts the game menu. /TEST exercises graphics plus the actual core game rules, including a five-wave victory, and captures all six real VGA screens. Build status is determined by CI. Do not substitute Irvine32 or a high-level game engine.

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

Each phase is proposed through a separate branch/PR and must meet its documented acceptance criteria before it is merged. Optional features must never block the core release.
