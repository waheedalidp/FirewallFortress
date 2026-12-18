; Persistent configuration. Screen 0 is the game, 1 the main menu.
screenId db 1
menuIndex db 0
mapId db 0
difficulty db 1
enhanced db 1
survival db 0
player db 17 dup(0)
nameLen db 0
encyIdx db 0
soundOn db 1
shakeOn db 1
audioTick dw 0
soundLive db 0
scanTick dw 0
uiTick dw 0
startCash dw 400,300,200
scaleHP dw 80,100,150
scaleSpeed dw 85,100,130
scaleCount dw 80,100,140
bossHealth dw 450,750,1200
stdTypes db 1,1,2,3,1,2,1,3
advTypes db 1,4,3,2,6,1,7,8
mapPtrs dw offset route0,offset route1,offset route2,offset route3
pathLen dw 0
pathEnd dw 0
joinDist dw 0
previewRadius dw 0
radii dw 100,96,128,150,108
saveFile db 'FF3.DAT',0
scratchFile db 'TST3.DAT',0
savePath dw offset saveFile
saveError db 0
; Record size 26, five per category, four maps x two modes x three difficulties x two game types.
signature dw 3346h
unlocked db 0
campaignClear db 0
awards db 8 dup(0)
lifetime dw 0
highs dw 48 dup(0)
lows dw 48 dup(0)
records db 6240 dup(0)
saveEnd label byte
savePad db 0
boardBase dw 0
rating db 0
grade db 'F',0
placeNum dw 0
isBest db 0
returnScore db 0
keyScan db 0
rowPos dw 0
itemPos dw 0
msgPtr dw 0
tempValue dw 0
clockText db '00:00',0
include TEXT.INC
gradeCopy db 0,0
