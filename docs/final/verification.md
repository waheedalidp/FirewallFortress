# Final verification matrix
| Area | Acceptance mechanism |
|---|---|
| Strict 8086 | .8086 source; positive control builds; negative PUSHA rejects |
| DOS compatibility | JWasm MZ header; DOSBox and DOSBox-X cputype=8086 |
| Graphics | Nine real VGA frame exports and pixel landmarks per emulator |
| Core | Legal full five-wave playthrough, exact 2500 points |
| Enhanced | Legal five-wave playthrough, detection, boss, upgrade and decoy assertions |
| Boundaries | Map edges, occupied/path cells, insufficient credits, full pools, saturating HP/score/credits |
| State | Menu/help/pause/resume/restart/loss/victory/clean exit |
| Polish | Isolated file round-trip, truncated file, lower score, two modes, speaker enable/mute/timer/pause, animation freeze and advance |
| Physical key path | Xvfb DOSBox session with actual X keyboard events, state captures and DOS return |
The deterministic tests call the same assembly procedures but accelerate simulation rather than wait for real-time ticks. Real keyboard automation is a separate smoke test. This is not exhaustive testing on physical 8086 hardware. Actual PC speaker audibility and the course-specific MASM/TASM version are only verified by a local human demo. CI records actual pass/fail and produces artifacts; do not claim green before the workflow succeeds.
