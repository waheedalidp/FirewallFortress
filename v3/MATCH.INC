detailsOpen db 0
detectedTicks db 0
wave dw 0
waveHP dw 0
wavesWon dw 0
available db 0
moving db 0
undoSlot db 0
dialog db 0
inspect db 0
prePause db 0
banner db 0
elapsed dw 0
battleTime dw 0
timePart dw 0
battlePart dw 0
spent dw 0
earned dw 0
deployed dw 0
upgrades dw 0
peak dw 0
combo dw 0
bestCombo dw 0
perfect dw 0
totalKills dw 0
killTable dw 9 dup(0)
achievement db 0
notice db 0
refund dw 0
refundLife db 0
levels db 32 dup(0)
towerKills db 32 dup(0)
disabled db 32 dup(0)
buildFx db 32 dup(0)
waveStart label byte
kinds db 96 dup(0)
supportFlags dw 96 dup(0)
lane dw 96 dup(0)
maxLife dw 96 dup(0)
hitFx dw 96 dup(0)
hitDmg dw 96 dup(0)
critFx dw 96 dup(0)
remaining dw 0
addsLeft dw 0
bossSlot dw 0
bossStage db 0
bossPending db 0
phaseWarn db 0
bossSummon db 0
activeEvent db 0
eventId db 0
eventTime dw 0
hitCount dw 0
waveEnd label byte
