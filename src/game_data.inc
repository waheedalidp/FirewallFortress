; Contiguous resettable mutable state, parallel fixed-size arrays.
state DB STATE_MENU
menuChoice DB 0
enhancedMode DB 0
difficulty DB 0 ; 0 normal, 1 easy, 2 hard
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
visualPhase DB 4
hitLife DB ENEMY_MAX DUP(0)
hitDamage DB ENEMY_MAX DUP(0)
rewardLife DB ENEMY_MAX DUP(0)
rewardCell DB ENEMY_MAX DUP(0)
lastEnemyPos DB ENEMY_MAX DUP(0)
shotEnemy DB DEF_MAX DUP(0)
placedLife DB DEF_MAX DUP(0)
preparing DB 0
statusCode DB 0
defFlash DB DEF_MAX DUP(0)
defTarget DB DEF_MAX DUP(0)
defGate DB DEF_MAX DUP(0) ; path index+1; 0 means no gate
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

backdropReady DB 0
visualClock DW 0
frameVisual DB 'VISUAL.RAW',0
frameReward DB 'REWARD.RAW',0
rewardText DB '+30 CR',0
hitText DB '-00',0
previewResult DB 0
lineX DW 0
lineY DW 0
lineEndX DW 0
lineEndY DW 0
lineDX DW 0
lineDY DW 0
lineStepX DW 0
lineStepY DW 0
lineStepOffsetY DW 0
lineErr DW 0
lineStyle DB 0
lineCount DB 0
frameGate DB 'GATE.RAW',0
frameLaser DB 'LASER.RAW',0
frameTracer DB 'TRACER.RAW',0
hintNoGate DB 'FW NEEDS A NEARBY BLUE PATH',0
hintGatePlaced DB 'GATE BUILT - SLOWS THREATS',0
hintFirewall DB 'ENTER PLACE - FW GATE',0
hintAV DB 'ENTER PLACE - AV LASER',0
hintIPS DB 'ENTER PLACE - IPS TRACERS',0
hintIDS DB 'ENTER PLACE - IDS SCAN',0
hintHoney DB 'ENTER PLACE - HONEY TRAP',0
framePrep DB 'PREP.RAW',0
frameBlocked DB 'BLOCK.RAW',0
frameShot DB 'SHOT.RAW',0
framePulse DB 'PULSE.RAW',0
hudBuild DB 'BUILD',0
hudLive DB 'LIVE',0
hintBuild DB 'ENTER PLACE - SPACE START WAVE - P PAUSE',0
hintLive DB 'ARROWS MOVE - ENTER PLACE - P PAUSE - ESC',0
hintPlaced DB 'PLACED - AUTO ATTACK',0
hintActivePlaced DB 'DEFENSE PLACED - AUTO ATTACK',0
hintRoad DB 'BLOCKED - MOVE OFF PATH',0
hintOccupied DB 'OCCUPIED - MOVE OR U UPGRADE',0
hintOccupiedCore DB 'OCCUPIED - CHOOSE EMPTY CELL',0
hintReadyEnhanced DB 'ENTER PLACE - U UPGRADE 75',0
hintMoney DB 'NEED CREDITS - PICK CHEAPER',0
hintFull DB 'DEFENSE LIMIT REACHED',0
hintInvalid DB 'INVALID SELECTION OR CELL',0
hintUpgrade DB 'UPGRADED - RANGE AND POWER',0
hintNoUpgrade DB 'UPGRADE 75 - LEVEL 2 MAX',0
hintEnemy DB 'RED THREATS - GREEN SERVER - GREEN CURSOR',0
hintReady DB 'ARROWS MOVE - ENTER PLACE',0
bestLabel DB 'BEST',0
diffNormal DB 'D NORMAL',0
diffEasy DB 'D EASY',0
diffHard DB 'D HARD',0
helpDifficulty DB 'D MENU DIFFICULTY - NORMAL BEST ONLY',0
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
help1 DB 'PROTECT GREEN SERVER FROM 5 WAVES',0
help2 DB 'ARROWS/WASD - MOVE - GREEN VALID RED BLOCK',0
help3 DB '1 FW50 GATE SLOWS - 2 AV100 LASER',0
help4 DB '3 IPS150 TRACERS - ENTER PLACE - SPACE',0
help5 DB 'BUILD FIRST - TOWERS ATTACK AUTOMATICALLY',0
help6 DB 'P PAUSE/RESUME - ESC MENU',0
help7 DB 'YELLOW PATH DOTS SHOW SELECTED TOWER RANGE',0
help8 DB 'M SOUND - SPACE STARTS EACH NEXT WAVE',0
helpBack DB 'ESC / ENTER - BACK',0
hudScore DB 'SCORE',0
hudHP DB 'HP',0
hudWave DB 'WAVE',0
hudCR DB 'CR',0
gameFW DB '1 FIREWALL 50',0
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

spacePrompt DB 'SPACE START',0
livePrompt DB 'P PAUSE ESC',0

ringX DW 0
ringY DW 0
ringR DB 0
ringRadius DB 48,32,64,80,48
ringCos DB 64,63,59,53,45,36,24,12,0,-12,-24,-36,-45,-53,-59,-63,-64,-63,-59,-53,-45,-36,-24,-12,0,12,24,36,45,53,59,63
ringSin DB 0,12,24,36,45,53,59,63,64,63,59,53,45,36,24,12,0,-12,-24,-36,-45,-53,-59,-63,-64,-63,-59,-53,-45,-36,-24,-12

aimX DW 0
aimY DW 0
aimDX DW 0
aimDY DW 0
