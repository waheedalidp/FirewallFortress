# Assembly source

`main.asm` initializes and exits DOS graphics. `graphics.inc` implements VGA primitives, palette, bitmap sprites and text. `graphics_demo.inc` renders the static Phase 03 scene. `graphics_tests.inc` validates memory boundaries and pixel output. Includes are part of one MASM-style translation unit; modules may be split into separately linked objects later.
