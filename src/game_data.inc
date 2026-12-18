; Contiguous resettable mutable state, parallel fixed-size arrays.
state DB STATE_MENU
menuChoice DB 0
enhancedMode DB 0
difficulty DB 0 ; 0 normal, 1 easy, 2 hard
exitFlag DB 0
shakeEnabled DB 0
encyPage DB 0
playerName DB 16 DUP(0),0
nameLength DB 0
clockLow DW 0
clockHigh DW 0
clockRepaint DB 0
scoreBack DB STATE_MENU
leaderFile DB 'FF21RANK.DAT',0
leaderTest DB 'FFRTST.DAT',0
leaderPath DW OFFSET leaderFile
leaderSignature DW 5236h
leaderRows DB RANK_COUNT*RANK_SIZE DUP(0)
leaderLow DW 6 DUP(0)
leaderHigh DW 6 DUP(0)
leaderEnd LABEL BYTE
leaderExtra DB 0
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
elapsedSeconds DW 0
combatSeconds DW 0
elapsedRemainder DW 0
combatRemainder DW 0
creditsEarned DW 0
creditsSpent DW 0
killCounts DW 5 DUP(0)
defKills DW DEF_MAX DUP(0)
totalKills DW 0
deployedCount DW 0
upgradeCount DW 0
comboCount DW 0
bestCombo DW 0
wavesCleared DB 0
waveStartHP DW 100
rating DB 0
rankLetter DB 'F'
leaderPosition DB 0
resultBest DB 0
bannerTicks DB 0
bannerClock DW 0
inspectFlag DB 0
rewardAmount DW ENEMY_MAX DUP(0)
enemyMaxHP DW ENEMY_MAX DUP(0)
enemySupport DB ENEMY_MAX DUP(0)
bossScheduled DB 0
bossAdds DB 0
bossReinforced DB 0
bossDefeated DB 0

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
sellPending DB 0
sellPrice DW 0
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
rewardText DB '+000 CR',0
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
hintRoad DB 'BLOCKED - RESERVED NETWORK PATH',0
hintOccupied DB 'R SELL - U UPGRADE - I INFO',0
hintOccupiedCore DB 'R SELL - I INFO',0
hintReadyEnhanced DB 'ENTER PLACE - U UPGRADE 75',0
sellAsk DB 'SELL FOR 000 CR?  Y YES  N NO',0
sellDone DB 'REFUND +000 CR',0
sellEmpty DB 'SELECT A TOWER TO SELL',0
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
helpDifficulty DB 'E MODE - D DIFFICULTY - I INSPECT',0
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
helpAdvanced DB 'LOCKED TOWERS UNLOCK EACH WAVE',0
helpUpgrade DB 'R SELL - U UPGRADE WAVE 4+',0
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
timerText DB '00:00',0
nameDefault DB 'PLAYER',0
hintLocked DB 'LOCKED - UNLOCK IN LATER WAVE',0
frameConfig DB 'CONFIG.RAW',0
frameEncy DB 'ENCYC.RAW',0
frameRanks DB 'RANKS.RAW',0
frameBanner DB 'BANNER.RAW',0
frameRoutes DB 'ROUTES.RAW',0
frameInspect DB 'INSPECT.RAW',0
menuConfig DB 'MODE AND DIFFICULTY',0
menuEncy DB 'CYBER ENCYCLOPEDIA',0
menuRanks DB 'SCOREBOARD',0
menuSettings DB 'SETTINGS',0
menuLabels DW OFFSET menuStart,OFFSET menuHelp,OFFSET menuConfig,OFFSET menuEncy,OFFSET menuRanks,OFFSET menuSettings,OFFSET menuExit
cfgTitle DB 'GAME CONFIGURATION',0
cfgMode DB 'E - CHANGE MODE',0
cfgDiff DB 'D - CHANGE DIFFICULTY',0
cfgBack DB 'ENTER / ESC - BACK',0
modeShortCore DB 'CORE',0
modeShortAdv DB 'ENHANCED',0
difficultyNames DW OFFSET diffShortNormal,OFFSET diffShortEasy,OFFSET diffShortHard
diffShortNormal DB 'NORMAL',0
diffShortEasy DB 'EASY',0
diffShortHard DB 'HARD',0
nameTitle DB 'PLAYER NAME 1-16',0
nameHint DB 'SPACE OK - ENTER START',0
nameHint2 DB 'BACKSPACE EDIT - ESC MENU',0
setTitle DB 'SETTINGS',0
setShake DB 'K - SCREEN SHAKE',0
setSound DB 'M - SOUND',0
rankTitle DB 'HALL OF DEFENDERS',0
rankHeadPos DB 'POS',0
rankHeadName DB 'PLAYER',0
rankHeadTime DB 'TIME',0
rankHeadScore DB 'SCORE',0
rankHeadRating DB 'RATE',0
rankHeadRank DB 'RANK',0
rankEmpty DB '---',0
rankLow DB 'LOWEST VICTORY SCORE',0
rankBack DB 'ESC BACK  E MODE  D DIFFICULTY',0
rankBackResult DB 'ESC RETURN TO RESULT',0
resultWin DB 'VICTORY - SYSTEM SECURED',0
resultLoss DB 'DEFEAT - SERVER BREACHED',0
resultTime DB 'TIME',0
resultCombat DB 'COMBAT',0
resultRating DB 'RATING',0
resultRank DB 'RANK',0
resultPosition DB 'BOARD POS',0
resultNoPos DB 'NOT TOP 5',0
resultBestText DB 'NEW BEST SCORE',0
resultWaves DB 'WAVES',0
resultKills DB 'MALWARE',0
resultEarn DB 'CR EARNED',0
resultSpent DB 'CR SPENT',0
resultDeploy DB 'TOWERS',0
resultUpgrade DB 'UPGRADES',0
resultCombo DB 'BEST COMBO',0
resultVirus DB 'VIRUS',0
resultWorm DB 'WORM',0
resultTrojan DB 'TROJAN',0
resultSpy DB 'SPY',0
resultBoss DB 'BOSS',0
resultKeys DB 'ENTER REPLAY  S SCORES  ESC MENU  X EXIT',0
resultTypeLabels DW OFFSET resultVirus,OFFSET resultWorm,OFFSET resultTrojan,OFFSET resultSpy,OFFSET resultBoss
rankNames DW OFFSET rankD,OFFSET rankC,OFFSET rankB,OFFSET rankA,OFFSET rankS
rankD DB 'CYBER RECRUIT',0
rankC DB 'NET GUARDIAN',0
rankB DB 'SPECIALIST',0
rankA DB 'ELITE DEFENDER',0
rankS DB 'CYBER SENTINEL',0
rankF DB 'BREACHED',0
lockText DB 'LOCK',0
bannerWave DB 'WAVE',0
waveNames DW OFFSET wave1Name,OFFSET wave2Name,OFFSET wave3Name,OFFSET wave4Name,OFFSET wave5Name
wave1Name DB 'FIRST INFECTION',0
wave2Name DB 'NETWORK OUTBREAK',0
wave3Name DB 'SILENT INTRUSION',0
wave4Name DB 'CRITICAL BREACH',0
wave5Name DB 'FINAL DEFENSE',0
bossName DB 'THE ENCRYPTOR',0
waveUnlocks DW OFFSET unlock1,OFFSET unlock2,OFFSET unlock3,OFFSET unlock4,OFFSET unlock5
unlock1 DB 'FIREWALL / AV AVAILABLE',0
unlock2 DB 'IPS UNLOCKED - NEW ROUTE',0
unlock3 DB 'IDS UNLOCKED - SPYWARE',0
unlock4 DB 'HNY / UPGRADES - NEW ROUTE',0
unlock5 DB 'ALL DEFENSES READY',0
unlockCore DB 'ALL CORE DEFENSES READY',0
unlockCore4 DB 'THIRD ROUTE NOW ACTIVE',0
bannerBonus DB 'WAVE CLEARED +100 CR',0
bossWarn DB 'FINAL BOSS INCOMING',0
bossBarText DB 'BOSS',0
inspectTitle DB 'TOWER INSPECTION',0
inspectDmg DB 'DAMAGE',0
inspectRange DB 'RANGE SQ',0
inspectLevel DB 'LEVEL',0
inspectKills DB 'KILLS',0
inspectUpgrade DB 'UPGRADE 75 CR IN WAVE 4+',0
inspectNone DB 'I - SELECT PLACED TOWER',0
inspectClose DB 'I CLOSE',0
encyTitle DB 'CYBER ENCYCLOPEDIA',0
encyReal DB 'REAL WORLD',0
encyGame DB 'IN THE GAME',0
encyBack DB 'LEFT / RIGHT - NEXT - ESC BACK',0
encyN0 DB 'VIRUS',0
encyN1 DB 'WORM',0
encyN2 DB 'TROJAN',0
encyN3 DB 'SPYWARE',0
encyN4 DB 'RANSOMWARE BOSS',0
encyN5 DB 'FIREWALL',0
encyN6 DB 'ANTIVIRUS',0
encyN7 DB 'IPS',0
encyN8 DB 'IDS',0
encyN9 DB 'HONEYPOT',0
encyNames DW OFFSET encyN0,OFFSET encyN1,OFFSET encyN2,OFFSET encyN3,OFFSET encyN4,OFFSET encyN5,OFFSET encyN6,OFFSET encyN7,OFFSET encyN8,OFFSET encyN9
encyR0 DB 'INFECTS FILES OR PROGRAMS.',0
encyR1 DB 'SELF REPLICATES ACROSS NETWORKS.',0
encyR2 DB 'DISGUISED AS LEGITIMATE SOFTWARE.',0
encyR3 DB 'SECRETLY COLLECTS INFORMATION.',0
encyR4 DB 'BLOCKS DATA AND DEMANDS PAYMENT.',0
encyR5 DB 'FILTERS TRAFFIC BY SECURITY RULES.',0
encyR6 DB 'DETECTS AND REMOVES MALWARE.',0
encyR7 DB 'DETECTS AND PREVENTS INTRUSIONS.',0
encyR8 DB 'MONITORS AND ALERTS ON THREATS.',0
encyR9 DB 'MONITORED DECOY FOR DETECTION.',0
encyRealPtrs DW OFFSET encyR0,OFFSET encyR1,OFFSET encyR2,OFFSET encyR3,OFFSET encyR4,OFFSET encyR5,OFFSET encyR6,OFFSET encyR7,OFFSET encyR8,OFFSET encyR9
encyG0 DB 'STANDARD THREAT. AV BONUS DAMAGE.',0
encyG1 DB 'FAST ENEMY. IPS RAPID FIRE.',0
encyG2 DB 'HEAVY ENEMY. USE COMBINED TOWERS.',0
encyG3 DB 'HIDDEN UNTIL IDS REVEALS IT.',0
encyG4 DB 'FINAL BOSS. ARMOR AND REINFORCEMENT.',0
encyG5 DB 'GATE DAMAGES AND DELAYS THREATS.',0
encyG6 DB 'GREEN LASER. BONUS VS VIRUS.',0
encyG7 DB 'RAPID CYAN SHOTS.',0
encyG8 DB 'REVEALS HIDDEN SPYWARE.',0
encyG9 DB 'SLOWS THREATS ON THE ROUTE.',0
encyGamePtrs DW OFFSET encyG0,OFFSET encyG1,OFFSET encyG2,OFFSET encyG3,OFFSET encyG4,OFFSET encyG5,OFFSET encyG6,OFFSET encyG7,OFFSET encyG8,OFFSET encyG9
encyArt DW OFFSET ArtVirus,OFFSET ArtWorm,OFFSET ArtTrojan,OFFSET ArtSpy,OFFSET ArtBoss,OFFSET ArtFirewall,OFFSET ArtAV,OFFSET ArtIPS,OFFSET ArtIDS,OFFSET ArtHoney
encyReward DB 'REWARD CR',0
encyCost DB 'COST CR',0
encyNote DB 'SIMULATED BEHAVIOR - EDUCATIONAL GAME',0
rowY DW 0

rankGlyphText DB 'F',0
testBuildList LABEL BYTE
 DB 2,2,2,45,2,65,3,87,3,67,3,107,3,92,3,94,3,112,3,114
 DB 3,132,3,134,3,152,3,154,3,174,3,151,3,155,3,72,3,54,3,55
 DB 3,56,3,57,3,58,3,59,3,95,3,96,3,97,3,98,3,99,3,9
 DB 3,10,3,11,3,12,3,13,3,14,3,15,3,16,3,17,3,18,0
testIDSList DB 4,45,4,64,4,92,4,154,0

rankHigh DB 'BEST',0
resultRankTitle DB 'PERFORMANCE',0
resultPB DB 'BEST',0
