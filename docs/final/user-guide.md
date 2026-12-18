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
Protect the central server for five waves. Begin with 100 HP and 300 credits on Normal (Easy 450; Hard 225). Towers fire automatically at revealed targets within range. Virus/Worm/Trojan/Spyware/Boss kills award 50/75/100/125/300 CR respectively. A cleared wave grants 100 CR and 200 points; no lost HP grants a further 50 CR and 100 points. Every third consecutive kill awards 50 combo points. Reserved route cells are blocked. Enemies reaching the server deduct HP; zero loses. Clear the last wave to win. Core has three defenses and three enemy types; Enhanced adds IDS, Honeypot, hidden Spyware, boss and upgrades. W1 FW/AV, W2 IPS and new route, W3 IDS (Enhanced), W4 new route and Honeypot/upgrades (Enhanced), W5 final. 

Use the Mode/Difficulty menu (E/D) and enter a player name of up to 16 characters including spaces. The six local leaderboards rank successful games by combined rating (40% score, 35% time, 25% HP), then raw score, shorter time and HP. S/A/B/C/D indicate performance; F indicates defeat. Pause is excluded from match time. Saved data is FF21RANK.DAT; deleting this file resets the new rankings. A writable game folder is required for persistence. Legacy FFSCORE.DAT is retained for compatibility. Results are shown only on match completion. I inspects a tower, K toggles the short wave shake in Settings, and S opens scores from the final card.

## v1.1 controls and visual feedback
Every wave starts in BUILD mode. Enemies remain frozen until Space is pressed. Move with arrows, select a tower with 1–5 and press Enter. Green cursor means a legal affordable placement; red means blocked, occupied or unaffordable. Yellow dots show reachable path cells when building. The footer explains errors and always shows Space Start during planning. During a live wave the tower and real target briefly flash when it attacks; the game still accepts placements. Press P to pause even during a build phase. Alt+Enter is DOSBox fullscreen on Windows. The suggested DOSBox setting is cycles=fixed 12000 for smoother display; game timing is based on BIOS ticks.

The game defaults to Core for beginners. Press E at the title screen for Enhanced mode.

## v1.2 combat
Firewall requires a path cell within 3 cells. Place next to the road to create an orange gate across the nearby road. Enemies that cross it wait one extra simulation tick (two if upgraded). Firewall still damages nearby revealed enemies. Antivirus deals bonus damage to Virus tokens and shows a green laser; IPS attacks rapidly with cyan tracer bursts; IDS and Honeypot display purple/orange connections. Effects show real recorded targets, and damage resolves immediately, not when an animated projectile arrives.

In v2.1, hover over an installed tower with the keyboard cursor and press R. Confirm the quoted credits with Y or cancel with N. Build returns the full cost, live combat returns 70% rounded down. Both include upgrades. The wave shake starts off. Classic v2.0 records remain in their original file.
