# v1.3 visual overhaul
- Original circuit-board visuals and 12x12 artwork.
- Proportional HP bars, visual-only movement interpolation, animated tracers, reward pops and placement/range highlights.
- Retains Core and Enhanced rules.

# Changelog

## Unreleased — Phase 01
- Establish project structure, documented core vs optional scope, architecture, visual design, roadmap, toolchain and acceptance tests.
- No playable build or runtime test completed yet.

## Unreleased — Phase 02
- Add the 8086 DOS smoke program and GNU/Linux JWasm build route; retain documented MASM/TASM command path.
- Add positive and negative CPU controls, DOSBox and DOSBox-X settings, CI checks and smoke-result evidence.
- No gameplay yet; verification depends on workflow results.

## Unreleased — Phase 03
- Add VGA palette, bounded pixel/rectangle routines, original bitmap font and transparent sprites.
- Render static game-board preview, HUD, defenses, enemies, server and cursor.
- Verify graphics primitives, capture actual VGA buffer and generate PNG evidence in both emulators.

## Unreleased — Phases 04–11
- Integrate menu and instructions, grid/cursor/path, enemy and tower pools, range/cooldowns, HP and economy, five waves, pause, restart, win/loss and clean exit.
- Add deterministic integration checks and real captures for six screens in both emulators.

## Unreleased — Phase 12
- Add selectable enhanced mode with IDS, Honeypot, Spyware, Ransomware boss and one tower upgrade.
- Keep Core mode and perform both complete five-wave playthroughs in CI, with direct optional-feature assertions and enhanced VGA captures.

## v1.0 — Phases 13–15
- Add independent persistent best scores, optional nonblocking PC speaker cues and animated route markers.
- Verify isolated file round-trip, invalid data, speaker gate and timing, pause and restart, defense-pool and score boundaries, and live keyboard navigation.
- Package source, executable, final guides and actual VGA captures. Course-specific MASM/TASM check remains a physical-lab acceptance item.

## v1.1 — Local gameplay feedback
- Compose full 320x200 frames offscreen in a dedicated far segment. Publish only complete frames with bounded VGA retrace synchronization.
- Build phase before every wave: Space launches; no enemy, HP or score updates while planning. Slower five-tick movement cadence.
- Green/red placement cursor, range markers on reachable path cells, textual placement feedback, actual target/tower attack flashes, numeric health, BUILD/LIVE indicator.
- New regression tests compare the complete front and back buffers, assert planning freeze, start/resume, path rejection, attack markers and next-wave preparation.

## v1.2 — Visible, distinct combat
- Firewall creates a visible directional gate on the nearest eligible blue path cell within three grid cells; crossing actually delays enemies.
- Antivirus fires a green beam with bonus Virus damage; IPS renders cyan tracer bursts. IDS and Honeypot use purple/orange attack connections.
- Bounded integer Bresenham renderer in the RAM frame buffer; real attack targets drive visuals.
- Regression checks verify gate placement and delay, no-gate rejection, bonus damage, tracer/beam pixels and existing playthroughs.

## v2.0
- Progressive unlocks and dynamic route activation, difficulty scaling, final boss armor/reinforcements.
- Malware-specific rewards, support rewards, combo, perfect wave and victory bonuses.
- Name entry, six persistent scoreboards, performance rating, full match stats, encyclopedia and tower inspection.
- Wave banner and brief optional shake; no intermediate results screen.
