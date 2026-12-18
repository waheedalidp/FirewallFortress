# Assembly source

`main.asm` initializes and exits DOS graphics. `graphics.inc` implements VGA primitives, palette, bitmap sprites and text. `graphics_demo.inc` renders the static Phase 03 scene. `graphics_tests.inc` validates memory boundaries and pixel output. Includes are part of one MASM-style translation unit; modules may be split into separately linked objects later.

Phases 04–11 introduce ui.inc, input.inc, map.inc, enemies.inc, defenses.inc, economy.inc, game_state.inc and core_tests.inc. game_data.inc holds mutable state. The old graphics demo module remains as Phase 03 source reference, but is not included by the playable executable.
