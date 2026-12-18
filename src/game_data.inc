; Contiguous resettable mutable state, parallel fixed-size arrays.
state DB STATE_MENU
menuChoice DB 0
enhancedMode DB 1
exitFlag DB 0
lastTickLow DW 0
lastTickHigh DW 0
soundEnabled DB 1
soundActive DB 0
soundTick DW 0
bestCore DW 0
bestEnhanced DW 0
scorePath DW OFFSET scoreFile
scoreFile DB 'FFSCORE.DAT',0
testScoreFile DB 'FFTEST.DAT',0
scoreBuffer DW 0,0,0
scoreExtra DB 0
resetBegin LABEL BYTE
animationFrame DB 0
serverHP DW 0
credits DW 0
score DW 0
wave DB 0
cursorX DB 0
cursorY DB 0
selected DB 0
remaining DB 0
spawned DB 0
spawnDelay DB 0
board DB 200 DUP(0)
enemyHP DW ENEMY_MAX DUP(0)
enemyType DB ENEMY_MAX DUP(0)
enemyPos DB ENEMY_MAX DUP(0)
enemyWait DB ENEMY_MAX DUP(0)
enemyReveal DB ENEMY_MAX DUP(0)
enemySlow DB ENEMY_MAX DUP(0)
defType DB DEF_MAX DUP(0)
defCell DB DEF_MAX DUP(0)
defCool DB DEF_MAX DUP(0)
defLevel DB DEF_MAX DUP(0)
resetEnd LABEL BYTE

framePulse DB 'PULSE.RAW',0
bestLabel DB 'BEST',0
soundLabel DB 'SOUND M',0
soundOn DB 'ON',0
soundOff DB 'OFF',0
numberBuf DB '00000',0
testBuildWave DB 0
testStep DB '00','$'
frameTitle DB 'TITLE.RAW',0
frameHelp DB 'HELP.RAW',0
frameGame DB 'FRAME.RAW',0
framePause DB 'PAUSE.RAW',0
frameLose DB 'LOSE.RAW',0
frameWin DB 'WIN.RAW',0
frameAdvanced DB 'ADV.RAW',0
frameBoss DB 'BOSS.RAW',0
modeCore DB 'MODE CORE - E TOGGLE',0
modeAdvanced DB 'MODE ENHANCED - E TOGGLE',0
helpAdvanced DB 'E MENU TOGGLE - 4 IDS75 5 HNY125',0
helpUpgrade DB 'U UPGRADE 75 - SELECT TOWER CELL',0
aFW DB '1 FW50',0
aAV DB '2 AV100',0
aIPS DB '3 IPS150',0
aIDS DB '4 IDS75',0
aHoney DB '5 HNY125',0
aFooter DB 'ARROWS ENTER DEPLOY U UPGRADE P PAUSE ESC',0
title1 DB 'FIREWALL',0
title2 DB 'FORTRESS',0
tagLine DB 'DEFEND  DETECT  SURVIVE',0
menuStart DB 'START GAME',0
menuHelp DB 'INSTRUCTIONS',0
menuExit DB 'EXIT TO DOS',0
brand DB 'COAL LAB CS 226L - AIR UNIVERSITY',0
keyMenu DB 'UP/DOWN ENTER - M SOUND',0
helpTitle DB 'INSTRUCTIONS',0
help1 DB 'PROTECT THE SERVER THROUGH 5 WAVES',0
help2 DB 'ARROWS OR WASD - MOVE CURSOR',0
help3 DB '1 FIREWALL 50 - 2 ANTIVIRUS 100',0
help4 DB '3 IPS 150 - ENTER DEPLOY',0
help5 DB 'DEFEAT THREATS TO EARN CREDITS',0
help6 DB 'P PAUSE/RESUME - ESC MENU',0
help7 DB 'PLACE DEFENSES BESIDE THE PATH',0
help8 DB 'M SOUND - VIRUS WORM TROJAN',0
helpBack DB 'ESC / ENTER - BACK',0
hudScore DB 'SCORE',0
hudHP DB 'HP',0
hudWave DB 'WAVE',0
hudCR DB 'CR',0
gameFW DB '1 FW 50',0
gameAV DB '2 AV 100',0
gameIPS DB '3 IPS 150',0
gameFooter DB 'ARROWS MOVE ENTER DEPLOY P PAUSE ESC MENU',0
pauseTitle DB 'PAUSED',0
pauseHelp DB 'P RESUME - ESC MENU',0
loseTitle DB 'SERVER BREACHED',0
winTitle DB 'SERVER SECURED',0
finalScore DB 'FINAL SCORE',0
endHelp DB 'ENTER PLAY AGAIN - ESC MENU',0
endExit DB 'X EXIT TO DOS',0
