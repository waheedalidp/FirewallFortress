# Visual design reference

Approved direction: original dark navy retro VGA cyber-grid, cyan and yellow HUD, bright pixel-art icons, circuit-board accents. The reviewed title, gameplay, pause and Game Over concept screenshots inform the design. They are not screenshots of a verified running DOS game.

- Title: original shield emblem, two-line Firewall Fortress title, "Defend. Detect. Survive.", Start, Instructions, Exit.
- Gameplay: high-contrast winding path, visible empty buildable cells, server on right, yellow placement cursor, enemy health bars; compact score/HP/wave/credit HUD.
- Core sprites: brick/firewall icon, green antivirus shield, blue IPS device; bug, worm and Trojan horse enemies. Original 16×16 or smaller pixel sprites. No copied assets.
- Bottom bar: 1 FW 50, 2 AV 100, 3 IPS 150 (initial balancing values); optional 4/5 disabled until ready. Clear input legend. Keep text readable at native resolution.
- Pause: static overlay reading PAUSED with P Resume and Esc Menu.
- Game Over: SERVER BREACHED, final score and Play Again/Exit; HUD HP must show zero. High score appears only if implemented.
- Victory: SERVER SECURED and final score; instructions and wave transition screens share palette.

Technical target: true Mode 13h 320×200; enlarged demos use integer scaling, no modern shader effects. Prefer static shapes and efficient integer drawing. Add animation/audio only after core rendering is stable. Original reference art should be added to assets/ when provided as a repository-ready asset package; no unverified image files are committed in Phase 01.
