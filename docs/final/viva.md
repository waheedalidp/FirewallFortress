# Viva preparation
| Question | Answer |
|---|---|
| Why .8086? | It restricts instruction selection to the target CPU. PUSHA is intentionally rejected in the negative test. |
| Why .MODEL SMALL? | One code and one data segment, each fitting within 64 KiB. |
| Why initialize DS? | At DOS EXE entry DS/ES originally address the PSP; DS must address program data. |
| Why VGA Mode 13h? | One byte per pixel, linear 320×200 frame buffer at A000:0000. |
| How is a pixel addressed? | Offset = y×320+x; color is one byte. |
| Why parallel arrays? | Predictable fixed memory, easy indexed addressing and no dynamic allocation. |
| How is collision detected? | Reaching final path cell damages the server; occupied route/tower cells reject placement. |
| How is targeting implemented? | Compare squared cell distance to squared range; no square root needed. |
| Why clamp HP? | Unsigned subtraction below zero wraps to a large value; compare first. |
| How do you avoid duplicate score? | Enemy HP becomes zero on defeat; all targeting skips inactive records. |
| How does pause work? | Only STATE_PLAY invokes simulation; resume rebases BIOS ticks. |
| How is timing handled? | INT 1Ah BIOS tick count; updates spaced by TICK_INTERVAL, no catch-up after long gaps. |
| Why PUSH/POP? | Preserve caller registers and keep procedures modular; stack balances on all paths. |
| What is the role of INT 16h? | BIOS keyboard status and key read, including scan codes for arrows. |
| What is the role of INT 21h? | DOS file create/read/write/close and process termination. |
| How is sound generated? | PIT channel 2 divisor and PC speaker gate at port 61h; timer-based stop, not blocking delay. |
| How is high score stored? | Six-byte signature-tagged record: magic word 4646h and two unsigned word scores, one per mode. |
| How does restart clear old enemies? | REP STOSB clears contiguous reset state; then reinitializes defaults and path. |
| Why are game modes separate? | Core acceptance remains independent of optional enhancements. |
| What are limitations? | Fixed path, one map, grid-based movement, small pools, no real cyber activity or networking. |
