# Firewall Fortress HD | Experimental playtest 01

Keep FFHD.EXE and HD.ART together. Extract to C:\FFHD and run in a fresh DOSBox session.

    mount c c:\ffhd
    c:
    cycles fixed 20000
    ffhd

Use Alt+Enter for full screen. A writable 64 KiB VBE bank A, 640-byte pitch, 640x480x8 mode 101h, and sufficient free conventional memory are required. Try the default SVGA S3 machine. Start with 20,000 cycles for this graphics experiment. Memory for the completed frame and board cache alone is 512,000 bytes. The renderer copies a full frame to the bank window. No guarantee of tear-free output or real 8086 hardware speed.

## Play one wave
You begin with 600 CR and 100 HP. Use arrows, 1-5 and Enter to build. The starting cursor is a good place for Antivirus. Place a Firewall next to a road. Put an IDS near the first bend to reveal Spyware, add IPS near the middle and a Honeypot at a turn. Space launches 12 enemies and one boss. You can keep building with earned credits. A normal leak costs 15 HP. A boss leak ends the game. P pauses/resumes. R restarts the entire demo. Esc exits to DOS.

All five towers are available immediately for testing. This separate graphics trial has no player profile, leaderboard, campaign progression, tower selling or upgrades. R is restart in this demo. It does not access the v2.0 saves.

## Build
In this folder, use JWasm with 'jwasm -mz -Fo=FFHD.EXE HD.ASM'. FONT.INC and prebuilt HD.ART are included. art.py is an optional offline pixel-art exporter using Pillow and DejaVu Sans Mono Bold. Game logic and VBE renderer are entirely in 8086 assembly. The CI shell scripts run from the hd folder or repository as indicated in the workflow. Run FFHD /TEST in a separate writable directory for accelerated simulation and raw screen captures. The interactive launch takes no arguments.
