# Firewall Fortress

**A tower defense game written in 16-bit x86 Assembly for DOS.** Defend a server against five waves of fictional malware. Place towers near bends, cover new routes as they open and stop the Ransomware boss before it reaches the server.

**[Download v3.1 for DOSBox (ZIP)](https://github.com/waheedalidp/FirewallFortress/raw/refs/heads/main/downloads/Firewall-Fortress-v3.1-DOS.zip)** · [8086 source](v3/FORTRESS.ASM) · [Screenshot gallery](https://firewall-fortress-8086.quietjam32768.chatgpt.site) · [Build and tests](v3/README.md)

![Wave five in Enhanced mode, with the Ransomware boss summoning reinforcements](docs/screenshots/FIELD.png)

*Firewall Fortress v3.1 HD • 640 × 480 • Air University Karachi • COAL Lab (CS 226L)*

## Run the game on Windows

1. Install [DOSBox](https://www.dosbox.com/download.php?main=1) and extract the game ZIP above to `C:\FG31`. GitHub’s **Code → Download ZIP** downloads the repository instead.
2. Check that `C:\FG31\FORTRESS.EXE`, `MENU.ART` and `MAP0.ART` through `MAP3.ART` are together. Open DOSBox.
3. Type each command below and press Enter.

```dos
mount c c:\fg31
c:
cycles fixed 20000
fortress
```

Select **Campaign**, enter your name and press Enter. Press **2** and **Enter** to place an Antivirus tower at the starting cursor. Press **Space** to launch the wave. Towers fire automatically. Press **Alt + Enter** to toggle full screen.

## Campaign and Survival

| Choose | What changes |
| --- | --- |
| Core | Use Firewall, Antivirus and IPS to defend the server for five waves. |
| Enhanced | Add IDS, Honeypot, upgrades, Spyware and a four-phase boss. |
| Difficulty | Easy, Normal and Hard start with 400, 300 and 200 credits respectively. |
| Survival | Clear all four campaign maps to unlock extended play with a boss every fifth wave. |

In **Mode and Difficulty**, press **E** to switch modes and **D** to cycle difficulty. The game stores progress and separate local leaderboards in `FF3.DAT`. Keep this file when updating from v3.0.

| Main menu | Wave two | Spyware detection |
| --- | --- | --- |
| ![Mode and difficulty in the menu](docs/screenshots/MENU.png) | ![New route and IPS unlocked](docs/screenshots/OPEN.png) | ![Revealed Spyware takes laser damage](docs/screenshots/EYE.png) |

An IPS can hit hidden Spyware directly. An IDS reveals Spyware so other towers can hit it too. In the final Enhanced wave, spread your defenses along the route so a local shutdown cannot disable them all.

## Controls

| Keys | Action |
| --- | --- |
| Arrows / WASD | Move the cursor |
| 1–5, Enter | Choose an unlocked defense and deploy it |
| Space / P / M | Launch the wave / pause or resume / toggle sound |
| I / U | Inspect / upgrade from wave four in Enhanced mode |
| G / Z | Relocate / undo the latest placement during planning |
| R, then Y or N | Confirm or cancel a sale. Refunds are 100% in planning and 70% during combat. |
| Esc | Return to the menu or exit to DOS from the menu |
| Enter / D / S / X at results | Replay / show details / open scores / return to DOS |

## Source and verification

The **[v3 directory](v3/)** contains the current game. Start with [FORTRESS.ASM](v3/FORTRESS.ASM) for the `.8086` directive, graphics and targeting. Follow [MAIN.INC](v3/MAIN.INC) for the BIOS clock and input loop, [ENGINE.INC](v3/ENGINE.INC) for waves and damage, and [RECORDS.INC](v3/RECORDS.INC) for scoring and persistence.

All gameplay runs in Assembly. [art.py](v3/art.py) exports artwork and map tables offline. The ready-to-play ZIP needs no Python or assembler. The graphics require VESA mode 101h.

[Automated test run](https://github.com/waheedalidp/FirewallFortress/actions/runs/50376674024) · [Assembly tests](v3/TEST.INC) · [Keyboard checks](v3/keys.sh) · [Full controls](v3/START.TXT)

The v3.1 tests cover scripted Normal campaigns on four maps in both modes, targeted difficulty checks, HUD redraws, Spyware targeting and keyboard navigation. They run in DOSBox and DOSBox-X, with a separate live keyboard check in DOSBox.

**Download SHA-256**  
`6bf032fa33ed78fd91105555b8930586f057c7e0fc7257eaaa10c9064c57ab7e`

### Earlier edition

[Classic v2.1](src/main.asm) runs at 320 × 200 in VGA mode 13h. The root [build scripts](scripts/), [Classic documentation](docs/final/) and [PLAY.BAT](PLAY.BAT) belong to that edition. Use [v3/](v3/) for the HD project.
