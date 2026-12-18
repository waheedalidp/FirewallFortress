# Phase 03 graphics engine

The game runs at VGA Mode 13h, with an original 16-color subset of the 256-entry DAC. The fixed 320×200 screen is written directly at A000h. Original 5×7 glyphs and 8×8 transparent sprites are stored in assembly data. This phase is deliberately a static visual demonstration rather than the playable game.

| Procedure | Parameters | Behavior |
|---|---|---|
| gfxMode | none | Set VGA 13h |
| gfxPaletteLoad | none | Set 16 RGB entries |
| gfxClear | BL palette index | Fill 64,000 bytes |
| gfxPutPixel | AX x, DX y, BL index | Reject invalid coordinates |
| gfxFillRect | AX x, DX y, CX width, SI height, BL index | Reject invalid origin/zero size and clip right/bottom |
| gfxSprite8 | AX x, DX y, DS:SI bitmap | 8×8 color indices, 0 transparent, clip per pixel |
| gfxText | AX x, DX y, DS:SI string, BL index | Uppercase 5×7 text and digits, 6px spacing |

Procedures preserve caller general registers and ES; flags undefined. DS must address shared program data. Drawing uses arithmetic, conditional jumps, stack preservation, rep stosw/stosb, bit operations, hardware palette I/O, and 8086 addressing. The demo macros load parameters and use registers as scratch.

Testing: 0/0 and 319/199 corner pixels, invalid origins, clipped rectangles and sprites, zero width, transparency, glyph pixel checks, sentinel at offset 64000. In /TEST mode, DOS creates FRAME.RAW from actual video memory before mode restoration. The host validates frame length, palette and layout landmarks, renders the 3x PNG without interpolating, and records results in both DOSBox and DOSBox-X. Normal mode waits for a key then restores text mode and exits. No gameplay is claimed; gameplay moves in later phases.
