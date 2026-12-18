menuTxt0 db 'CAMPAIGN',0
menuTxt1 db 'SURVIVAL',0
menuTxt2 db 'MAP SELECTION',0
menuTxt3 db 'MODE AND DIFFICULTY',0
menuTxt4 db 'CYBER ENCYCLOPEDIA',0
menuTxt5 db 'ACHIEVEMENTS',0
menuTxt6 db 'LEADERBOARD',0
menuTxt7 db 'INSTRUCTIONS',0
menuTxt8 db 'SETTINGS',0
menuTxt9 db 'EXIT TO DOS',0
menuTxtList dw offset menuTxt0,offset menuTxt1,offset menuTxt2,offset menuTxt3,offset menuTxt4,offset menuTxt5,offset menuTxt6,offset menuTxt7,offset menuTxt8,offset menuTxt9
modeTxt0 db 'CORE',0
modeTxt1 db 'ENHANCED',0
modeTxtList dw offset modeTxt0,offset modeTxt1
diffTxt0 db 'EASY',0
diffTxt1 db 'NORMAL',0
diffTxt2 db 'HARD',0
diffTxtList dw offset diffTxt0,offset diffTxt1,offset diffTxt2
mapTxt0 db 'MOTHERBOARD',0
mapTxt1 db 'DATA CENTER',0
mapTxt2 db 'DARK NETWORK',0
mapTxt3 db 'CRITICAL INFRASTRUCTURE',0
mapTxtList dw offset mapTxt0,offset mapTxt1,offset mapTxt2,offset mapTxt3
badgeTxt0 db 'PERFECT DEFENDER',0
badgeTxt1 db 'SPEED RUNNER',0
badgeTxt2 db 'CYBER LEGEND',0
badgeTxt3 db 'VIRUS HUNTER',0
badgeTxt4 db 'UNTOUCHABLE',0
badgeTxt5 db 'BOSS SLAYER',0
badgeTxt6 db 'MASTER STRATEGIST',0
badgeTxt7 db 'SURVIVAL KING',0
badgeTxtList dw offset badgeTxt0,offset badgeTxt1,offset badgeTxt2,offset badgeTxt3,offset badgeTxt4,offset badgeTxt5,offset badgeTxt6,offset badgeTxt7
reqTxt0 db 'WIN WITH FULL HP',0
reqTxt1 db 'WIN IN 240 SEC',0
reqTxt2 db 'HARD S RANK',0
reqTxt3 db '100 VIRUSES',0
reqTxt4 db '3 CLEAN WAVES',0
reqTxt5 db 'BEAT BOSS',0
reqTxt6 db 'WIN WITH 8 TOWERS',0
reqTxt7 db '10 SURVIVAL WAVES',0
reqTxtList dw offset reqTxt0,offset reqTxt1,offset reqTxt2,offset reqTxt3,offset reqTxt4,offset reqTxt5,offset reqTxt6,offset reqTxt7
enemyTxt0 db 'VIRUS',0
enemyTxt1 db 'WORM',0
enemyTxt2 db 'TROJAN',0
enemyTxt3 db 'SPYWARE',0
enemyTxt4 db 'RANSOMWARE',0
enemyTxt5 db 'MUTANT',0
enemyTxt6 db 'GLITCH',0
enemyTxt7 db 'CORRUPTOR',0
enemyTxt8 db 'FIREWALL',0
enemyTxt9 db 'ANTIVIRUS',0
enemyTxt10 db 'IPS',0
enemyTxt11 db 'IDS',0
enemyTxt12 db 'HONEYPOT',0
enemyTxtList dw offset enemyTxt0,offset enemyTxt1,offset enemyTxt2,offset enemyTxt3,offset enemyTxt4,offset enemyTxt5,offset enemyTxt6,offset enemyTxt7,offset enemyTxt8,offset enemyTxt9,offset enemyTxt10,offset enemyTxt11,offset enemyTxt12
realTxt0 db 'ATTACHES TO FILES',0
realTxt1 db 'SPREADS BETWEEN SYSTEMS',0
realTxt2 db 'DISGUISES ITSELF AS TRUSTED SOFTWARE',0
realTxt3 db 'SECRETLY COLLECTS DATA',0
realTxt4 db 'LOCKS DATA AND DEMANDS PAYMENT',0
realTxt5 db 'FICTIONAL VARIANT',0
realTxt6 db 'FICTIONAL SPEED THREAT',0
realTxt7 db 'FICTIONAL DISRUPTOR',0
realTxt8 db 'FILTERS NETWORK TRAFFIC',0
realTxt9 db 'DETECTS AND REMOVES MALWARE',0
realTxt10 db 'BLOCKS SUSPICIOUS TRAFFIC',0
realTxt11 db 'ALERTS ON SUSPICIOUS ACTIVITY',0
realTxt12 db 'DECOY FOR OBSERVING INTRUSIONS',0
realTxtList dw offset realTxt0,offset realTxt1,offset realTxt2,offset realTxt3,offset realTxt4,offset realTxt5,offset realTxt6,offset realTxt7,offset realTxt8,offset realTxt9,offset realTxt10,offset realTxt11,offset realTxt12
playTxt0 db 'GROUP ATTACKS   USE ANTIVIRUS',0
playTxt1 db 'SPLITS INTO TWO   USE IPS',0
playTxt2 db 'ARMORED   IPS BYPASSES ARMOR',0
playTxt3 db 'HIDDEN UNTIL IDS REVEALS IT',0
playTxt4 db 'ARMOR  SUMMON  SHUTDOWN  RAGE',0
playTxt5 db 'REGENERATES HP   FOCUS FIRE',0
playTxt6 db 'SPEED BURSTS   USE HONEYPOT',0
playTxt7 db 'JAMS NEARBY TOWERS   USE RANGE',0
playTxt8 db 'PLACE BESIDE ROAD TO SLOW AND HIT',0
playTxt9 db 'GREEN LASER   BONUS AGAINST VIRUS',0
playTxt10 db 'RAPID TRACERS   ARMOR PIERCING',0
playTxt11 db 'REVEALS SPYWARE IN RANGE',0
playTxt12 db 'SLOWS TARGETS WITH GOLD PULSES',0
playTxtList dw offset playTxt0,offset playTxt1,offset playTxt2,offset playTxt3,offset playTxt4,offset playTxt5,offset playTxt6,offset playTxt7,offset playTxt8,offset playTxt9,offset playTxt10,offset playTxt11,offset playTxt12
evtTxt0 db 'DEFEND THE SERVER',0
evtTxt1 db 'NETWORK SURGE',0
evtTxt2 db 'EMERGENCY FUNDING 150 CR',0
evtTxt3 db 'SYSTEM OVERLOAD',0
evtTxt4 db 'ZERO DAY ATTACK',0
evtTxt5 db 'SECURITY PATCH 10 HP',0
evtTxt6 db 'POWER BOOST',0
evtTxtList dw offset evtTxt0,offset evtTxt1,offset evtTxt2,offset evtTxt3,offset evtTxt4,offset evtTxt5,offset evtTxt6
phaseTxt0 db 'BOSS INCOMING',0
phaseTxt1 db 'ARMOR',0
phaseTxt2 db 'SUMMON',0
phaseTxt3 db 'JAM',0
phaseTxt4 db 'RAGE',0
phaseTxtList dw offset phaseTxt0,offset phaseTxt1,offset phaseTxt2,offset phaseTxt3,offset phaseTxt4
waveTxt0 db 'FIRST INFECTION',0
waveTxt1 db 'NETWORK OUTBREAK',0
waveTxt2 db 'SILENT INTRUSION',0
waveTxt3 db 'CRITICAL BREACH',0
waveTxt4 db 'FINAL DEFENSE',0
waveTxt5 db 'SURVIVAL',0
waveTxtList dw offset waveTxt0,offset waveTxt1,offset waveTxt2,offset waveTxt3,offset waveTxt4,offset waveTxt5
hintTxt0 db 'SPACE TO LAUNCH',0
hintTxt1 db 'EMPTY GROUND  FW BY ROAD',0
hintTxt2 db 'INSUFFICIENT CREDITS',0
hintTxt3 db 'DEFENSE LOCKED',0
hintTxt4 db 'UPGRADE ONCE FROM W4',0
hintTxt5 db 'SELECT A TOWER',0
hintTxtList dw offset hintTxt0,offset hintTxt1,offset hintTxt2,offset hintTxt3,offset hintTxt4,offset hintTxt5
toggleTxt0 db 'OFF',0
toggleTxt1 db 'ON',0
toggleTxtList dw offset toggleTxt0,offset toggleTxt1
rankTxt0 db 'CYBER SENTINEL',0
rankTxt1 db 'ELITE DEFENDER',0
rankTxt2 db 'SPECIALIST',0
rankTxt3 db 'NET GUARDIAN',0
rankTxt4 db 'CYBER RECRUIT',0
rankTxt5 db 'SYSTEM BREACHED',0
rankTxtList dw offset rankTxt0,offset rankTxt1,offset rankTxt2,offset rankTxt3,offset rankTxt4,offset rankTxt5
helpTxt0 db 'ARROWS OR WASD    MOVE CURSOR',0
helpTxt1 db '1 TO 5            SELECT DEFENSE',0
helpTxt2 db 'ENTER             PLACE ON EMPTY GROUND',0
helpTxt3 db 'SPACE             START WAVE',0
helpTxt4 db 'G THEN ENTER      MOVE IN BUILD  G CANCEL',0
helpTxt5 db 'Z                 UNDO LAST BUILD',0
helpTxt6 db 'R THEN Y OR N     SELL  100 OR 70 PERCENT',0
helpTxt7 db 'I                 INSPECT TOWER',0
helpTxt8 db 'U                 UPGRADE FOR 75 CR FROM W4',0
helpTxt9 db 'P PAUSE   M SOUND   ESC MENU',0
helpTxt10 db 'PROTECT THE SERVER FOR FIVE WAVES',0
helpTxt11 db 'ENHANCED ADDS IDS  DECOY AND FINAL BOSS',0
helpTxtList dw offset helpTxt0,offset helpTxt1,offset helpTxt2,offset helpTxt3,offset helpTxt4,offset helpTxt5,offset helpTxt6,offset helpTxt7,offset helpTxt8,offset helpTxt9,offset helpTxt10,offset helpTxt11
strings0 db 'FIREWALL FORTRESS',0
strings1 db 'DEFEND   DETECT   SURVIVE',0
strings2 db 'UP DOWN    ENTER SELECT    ESC EXIT',0
strings3 db 'ENTER OR ESC BACK',0
strings4 db 'LOCKED',0
strings5 db 'PLAYER NAME',0
strings6 db '16 CHARACTERS   ENTER TO START',0
strings7 db 'E    CHANGE MODE',0
strings8 db 'D    DIFFICULTY',0
strings9 db 'LEFT RIGHT   ENTER TO SELECT',0
strings10 db 'LEFT RIGHT   BROWSE',0
strings11 db 'REAL WORLD',0
strings12 db 'IN GAME',0
strings13 db 'UNLOCKED',0
strings14 db 'K   WAVE SHAKE',0
strings15 db 'M   SOUND',0
strings16 db 'PLAYER             TIME   SCORE   RATE  RANK',0
strings17 db 'E MODE  D LEVEL  T MAP  V TYPE  ESC BACK',0
strings18 db 'BEST',0
strings19 db 'LOW',0
strings20 db 'WAVE',0
strings21 db 'MOVE THEN ENTER   G CANCEL',0
strings22 db 'SELL FOR',0
strings23 db 'Y YES    N NO',0
strings24 db 'TOWER INFO',0
strings25 db 'LEVEL',0
strings26 db 'KILLS',0
strings27 db 'RANGE',0
strings28 db 'DAMAGE',0
strings29 db 'PAUSED   P TO RESUME',0
strings30 db 'VICTORY   SYSTEM SECURED',0
strings31 db 'GAME OVER   SERVER BREACHED',0
strings32 db 'SCORE',0
strings33 db 'RATING',0
strings34 db 'TIME',0
strings35 db 'COMBAT',0
strings36 db 'SERVER HP',0
strings37 db 'WAVES',0
strings38 db 'MALWARE',0
strings39 db 'BEST COMBO',0
strings40 db 'CR EARNED',0
strings41 db 'CR SPENT',0
strings42 db 'DEPLOYED',0
strings43 db 'UPGRADES',0
strings44 db 'BOARD POS',0
strings45 db 'NEW BEST',0
strings46 db 'ENTER REPLAY   S SCORES   ESC MENU   X EXIT',0
strings47 db 'SAVE FAILED',0
strings48 db 'LOW HP',0
strings49 db 'COMBO',0
strings50 db 'REFUND',0
strings51 db 'CRIT',0
strings52 db 'V3 0',0
strings53 db 'LOCK',0
strings54 db 'SURVIVAL UNLOCKS AFTER THE FOURTH MAP',0
strings55 db 'ESC BACK',0
strings56 db 'PLAYER             TIME   SCORE   WAVE  RANK',0
strings57 db 'NOT TOP 5',0
strings58 db 'MINI',0
strings59 db 'WAVE CLEARED',0
strings60 db 'IDS UNLOCKED',0
strings61 db 'NEW ROUTE AND IPS',0
strings62 db 'NEW ROUTE',0
strings63 db 'BOSS INCOMING',0
strings64 db 'FIREWALL AND ANTIVIRUS',0
strings65 db 'HONEY AND UPGRADES',0
strings66 db 'ESC MENU',0
strings67 db 'RANK',0
strings68 db 'TOP FIVE',0
strings69 db 'CREDITS',0
strings70 db 'COST',0
strings71 db 'WAVE START',0
stringsList dw offset strings0,offset strings1,offset strings2,offset strings3,offset strings4,offset strings5,offset strings6,offset strings7,offset strings8,offset strings9,offset strings10,offset strings11,offset strings12,offset strings13,offset strings14,offset strings15,offset strings16,offset strings17,offset strings18,offset strings19,offset strings20,offset strings21,offset strings22,offset strings23,offset strings24,offset strings25,offset strings26,offset strings27,offset strings28,offset strings29,offset strings30,offset strings31,offset strings32,offset strings33,offset strings34,offset strings35,offset strings36,offset strings37,offset strings38,offset strings39,offset strings40,offset strings41,offset strings42,offset strings43,offset strings44,offset strings45,offset strings46,offset strings47,offset strings48,offset strings49,offset strings50,offset strings51,offset strings52,offset strings53,offset strings54,offset strings55,offset strings56,offset strings57,offset strings58,offset strings59,offset strings60,offset strings61,offset strings62,offset strings63,offset strings64,offset strings65,offset strings66,offset strings67,offset strings68,offset strings69,offset strings70,offset strings71
