# Firewall Fortress v3.1

This directory contains the HD game. The root src/ and original build scripts remain the separate v2.1 Classic edition. [Download the playable ZIP](https://github.com/waheedalidp/FirewallFortress/raw/refs/heads/main/downloads/Firewall-Fortress-v3.1-DOS.zip) or see [START.TXT](START.TXT) for controls. The release archive includes the prebuilt VBE graphics assets and DOS MZ executable. No Python runtime is needed to play or to assemble with the supplied data.

## Build and test

From v3/ with JWasm 2.20 available, run `jwasm -mz -Fo=FORTRESS.EXE -Fl=V3.LST FORTRESS.ASM`. A strict .8086 directive applies to the entire program. The entry source includes the other modules. Keep MENU.ART and the four MAP*.ART files with the executable. To regenerate static artwork and coordinate tables, run `python3 art.py 0`, then repeat with arguments 1, 2, 3 in that order. Pillow and DejaVu Sans Mono Bold are used only in the offline artwork export. The exported table is MAPS.INC.

From the repository root the v3 workflow runs `bash v3/check.sh` with FF_ASSEMBLER set to the pinned assembler. This uses the repository tests/ DOSBox configurations, Xvfb, xdotool, ImageMagick and Pillow. The game accepts /TEST in a dedicated writable working folder for accelerated assembly tests, scratch records and raw VGA captures. Run the interactive game with no arguments.

## Architecture

- FORTRESS.ASM initializes DOS/VBE, loads one map, maps scanlines to segmented memory, draws sprites, resolves target distances and switches 64 KiB video banks. A 307,200-byte frame and 204,800-byte board cache reside in separate far segments. Only one map is resident. BIOS mode 101h must expose a readable/writable window A, 640-byte pitch and 64 KiB window.
- ENGINE.INC constructs waves and branch joins, handles enemy movement, support, armor, boss thresholds, events, credits and scoring. Enemy arrays hold 96 slots per wave including split children. Tower capacity is 32.
- KEYS.INC dispatches BIOS keys and manages player input, upgrades, removals and relocation. MAIN.INC handles BIOS ticks, PC speaker and DOS control flow. UI.INC renders menus, statistics, overlays and effects. DATA.INC and MATCH.INC separate shared and per-run data.
- RECORDS.INC stores 48 local categories with five 26-byte records each. TEST.INC exercises the same game procedures in accelerated mode. The tests do not replace live playtesting.
- The four five-wave campaign maps are individually selectable after unlocking. A deterministic event rotation keeps equivalent ranked runs comparable. Survival stops at the 16-bit wave limit. Score and credit balances saturate at 65,535. Display time caps at 99:59. Very long survival runs may reach these limits.
- The 8086 CPU instruction target and the VESA display requirement are separate. Use DOSBox with an SVGA adapter and sufficient conventional memory. Physical hardware performance and the instructor's precise MASM/TASM versions require separate validation.

Before submission, fill the three student names and roll numbers in FORTRESS.ASM. The submission report and presentation are separate deliverables.
