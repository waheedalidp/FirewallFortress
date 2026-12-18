# Firewall Fortress — User guide
## Run
Extract the release ZIP, install DOSBox or DOSBox-X on your computer, then open the emulator. Mount the extracted folder (replace the example with your actual Windows path):
```
mount c C:\Games\FirewallFortress
c:
FORTRESS.EXE
```
The game is a 16-bit DOS MZ executable, not a Windows native executable. Do not double-click it on 64-bit Windows. Use a writable directory so high score can be saved.
## Controls
| Key | Action |
|---|---|
| Up/Down or W/S | Menu selection |
| Enter | Open menu choice or deploy tower |
| E | Toggle Core/Enhanced on title |
| M | Toggle PC speaker |
| Arrow keys or WASD | Move cursor |
| 1/2/3 | Firewall/Antivirus/IPS (50/100/150 credits) |
| 4/5 | IDS/Honeypot in Enhanced mode (75/125 credits) |
| U | Upgrade placed tower once (75 credits, Enhanced) |
| P | Pause/resume |
| Esc | Back to menu; from menu exit DOS |
| Enter / X at end | Restart / exit DOS |
## Goal
Protect the central server for five waves. Begin with 100 HP and 300 credits. Towers fire automatically at revealed targets within range; destroyed enemies award 50 points and 30 credits. A cleared nonfinal wave awards 40 credits. Route cells are blocked. Enemies reaching the server deduct HP; zero loses. Clear the last wave to win. Core has three defenses and three enemy types; Enhanced adds IDS, Honeypot, hidden Spyware, boss and upgrades.
Best scores are separate per mode and written after a completed run to FFSCORE.DAT (6 bytes). If the file cannot be read, the game begins with zero best scores. If the directory is unwritable, scores remain available only for the session. Removing this file resets saved scores.
