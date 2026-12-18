; All UI coordinates are in native 640x480 pixels.
txt macro xx,yy,lab,colour
 mov si,offset lab
 mov ax,xx
 mov dx,yy
 mov bl,colour
 call printText
endm
val macro xx,yy,amount,colour
 mov bp,amount
 mov ax,xx
 mov dx,yy
 mov bl,colour
 call number
endm
boxx macro xx,yy,ww,hh,colour
 mov ax,xx
 mov dx,yy
 mov cx,ww
 mov bp,hh
 mov bl,colour
 call fillBox
endm
groupText macro xx,yy,arr,idx,colour
 xor bx,bx
 mov bl,idx
 shl bx,1
 mov si,arr[bx]
 mov ax,xx
 mov dx,yy
 mov bl,colour
 call printText
endm
formatTime proc near
 xor dx,dx
 mov bx,60
 div bx
 push dx
 mov bl,10
 div bl
 add ax,3030h
 mov word ptr clockText,ax
 pop ax
 div bl
 add ax,3030h
 mov word ptr clockText[3],ax
 ret
formatTime endp
render proc near
 cmp screenId,0
 jne uiPage
 cmp playState,3
 jae results
 jmp draw
uiPage:
 boxx 0,0,640,480,1
 boxx 0,0,640,4,8
 boxx 0,475,640,5,6
 boxx 14,16,612,53,3
 txt 30,34,strings0,9
 txt 549,34,strings52,8
 cmp screenId,1
 je uiMenu
 cmp screenId,11
 je uiName
 xor bx,bx
 mov bl,screenId
 dec bx
 shl bx,1
 mov si,menuTxtList[bx]
 mov ax,28
 mov dx,88
 mov bl,12
 call printText
 cmp screenId,7
 je uiScores
 cmp screenId,5
 je uiEncy
 cmp screenId,6
 je uiAwards
 cmp screenId,8
 je uiHelp
 cmp screenId,4
 je uiConfig
 cmp screenId,3
 je uiMap
 txt 70,185,strings14,9
 groupText 408,185,toggleTxtList,shakeOn,11
 txt 70,245,strings15,9
 groupText 408,245,toggleTxtList,soundOn,11
 jmp uiBack
uiName:
 txt 210,140,strings5,8
 boxx 180,196,280,54,4
 txt 212,215,player,12
 txt 138,301,strings6,9
 txt 257,418,strings55,15
 jmp present
uiMenu:
 txt 32,86,strings1,7
 boxx 16,118,355,307,2
 mov itemPos,0
 mov rowPos,132
umRows:
 mov ax,itemPos
 cmp al,menuIndex
 jne umPlain
 mov dx,rowPos
 sub dx,6
 mov ax,22
 mov cx,342
 mov bp,26
 mov bl,5
 call fillBox
 groupText 40,rowPos,menuTxtList,byte ptr itemPos,12
 jmp umNext
umPlain:
 groupText 40,rowPos,menuTxtList,byte ptr itemPos,9
umNext:
 add rowPos,29
 inc itemPos
 cmp itemPos,10
 jb umRows
 boxx 385,118,238,307,3
 mov ax,486
 mov dx,143
 mov bl,11
 call icon
 groupText 404,200,modeTxtList,enhanced,8
 groupText 404,230,diffTxtList,difficulty,12
 txt 404,276,strings18,15
 mov survival,0
 call category
 val 404,300,highs[di],11
 cmp campaignClear,1
 je umInfo
 cmp menuIndex,1
 jne umInfo
 txt 24,440,strings54,13
 jmp present
umInfo:
 txt 24,440,strings2,15
 jmp present
uiConfig:
 txt 56,175,strings7,9
 groupText 365,175,modeTxtList,enhanced,11
 txt 56,234,strings8,9
 groupText 365,234,diffTxtList,difficulty,12
 jmp uiBack
uiMap:
 mov itemPos,0
 mov rowPos,160
umaps:
 mov ax,itemPos
 cmp al, mapId
 jne umOther
 groupText 50,rowPos,mapTxtList,byte ptr itemPos,12
 jmp umMapNext
umOther:
 groupText 50,rowPos,mapTxtList,byte ptr itemPos,9
 mov ax,itemPos
 cmp al,unlocked
 jbe umMapNext
 txt 474,rowPos,strings4,13
umMapNext:
 add rowPos,52
 inc itemPos
 cmp itemPos,4
 jb umaps
 txt 68,430,strings9,7
 jmp present
uiHelp:
 mov itemPos,0
 mov rowPos,127
uhLoop:
 groupText 36,rowPos,helpTxtList,byte ptr itemPos,9
 add rowPos,24
 inc itemPos
 cmp itemPos,12
 jb uhLoop
 jmp uiBack
uiEncy:
 groupText 48,150,enemyTxtList,encyIdx,12
 mov bl,encyIdx
 cmp bl,8
 jae ueTower
 add bl,6
 cmp bl,11
 jb ueIcon
 add bl,3
 jmp ueIcon
ueTower:
 sub bl,7
ueIcon:
 mov ax,514
 mov dx,135
 call icon
 txt 48,214,strings11,11
 groupText 48,242,realTxtList,encyIdx,9
 txt 48,298,strings12,8
 groupText 48,326,playTxtList,encyIdx,9
 xor bx,bx
 mov bl,encyIdx
 shl bx,1
 cmp bx,16
 jae ueCost
 mov ax,pay[bx]
 jmp uePrint
ueCost:
 mov ax,cost[bx-16]
uePrint:
 mov tempValue,ax
 txt 48,372,strings69,15
 val 166,372,tempValue,12
 txt 48,424,strings10,7
 jmp present
uiAwards:
 mov rowPos,137
 mov itemPos,0
uaLoop:
 groupText 26,rowPos,badgeTxtList,byte ptr itemPos,9
 groupText 288,rowPos,reqTxtList,byte ptr itemPos,15
 mov bx,itemPos
 cmp awards[bx],1
 jne uaNext
 boxx 585,rowPos,18,14,11
uaNext:
 inc itemPos
 add rowPos,34
 cmp itemPos,8
 jb uaLoop
uiBack:
 txt 185,436,strings3,7
 jmp present

uiScores:
 groupText 30,118,mapTxtList,mapId,7
 groupText 335,118,modeTxtList,enhanced,11
 groupText 491,118,diffTxtList,difficulty,12
 cmp survival,1
 je usSurv
 txt 30,150,strings16,8
 jmp usRows
usSurv:
 txt 30,150,strings56,8
usRows:
 call category
 mov ax,boardBase
 mov itemPos,ax
 mov rowPos,186
usLoop:
 mov bx,itemPos
 cmp records[bx],0
 je usNext
 lea si,records[bx]
 mov ax,30
 mov dx,rowPos
 mov bl,9
 call printText
 mov bx,itemPos
 mov ax,word ptr records[bx+20]
 call formatTime
 txt 258,rowPos,clockText,7
 mov bx,itemPos
 mov ax,word ptr records[bx+18]
 mov tempValue,ax
 val 342,rowPos,tempValue,12
 mov bx,itemPos
 xor ax,ax
 mov al,records[bx+17]
 cmp survival,1
 jne usRate
 mov ax,word ptr records[bx+24]
usRate:
 mov tempValue,ax
 val 436,rowPos,tempValue,11
 mov bx,itemPos
 mov al,records[bx+23]
 mov gradeCopy,al
 txt 548,rowPos,gradeCopy,12
usNext:
 add itemPos,26
 add rowPos,34
 cmp rowPos,356
 jb usLoop
 call category
 mov ax,lows[di]
 mov tempValue,ax
 txt 332,382,strings19,15
 val 423,382,tempValue,9
 call category
 mov ax,highs[di]
 mov tempValue,ax
 txt 30,382,strings18,15
 val 105,382,tempValue,12
 cmp returnScore,1
 je uiBack
 txt 30,438,strings17,7
 jmp present
render endp

statLine macro xx,yy,lab,amount
 txt xx,yy,lab,7
 val xx+160,yy,amount,9
endm
results proc near
 boxx 0,0,640,480,1
 boxx 14,14,612,48,3
 cmp playState,3
 jne resLose
 txt 130,29,strings30,11
 call fireworks
 jmp resBody
resLose:
 txt 130,29,strings31,13
resBody:
 txt 30,79,player,9
 txt 245,79,strings67,7
 txt 310,79,grade,12
 mov bl,grade
 cmp bl,'F'
 je resF
 cmp bl,'S'
 je resS
 sub bl,'A'-1
 jmp resName
resF:
 mov bl,5
 jmp resName
resS:
 xor bl,bl
resName:
 xor bh,bh
 shl bx,1
 mov si,rankTxtList[bx]
 mov ax,367
 mov dx,79
 mov bl,12
 call printText
 statLine 30,113,strings32,score
 xor ax,ax
 mov al,rating
 mov tempValue,ax
 statLine 340,113,strings33,tempValue
 txt 30,138,strings34,7
 mov ax,elapsed
 call formatTime
 txt 190,138,clockText,9
 txt 340,138,strings35,7
 mov ax,battleTime
 call formatTime
 txt 500,138,clockText,9
 statLine 30,163,strings36,hp
 statLine 340,163,strings37,wavesWon
 statLine 30,188,strings38,totalKills
 statLine 340,188,strings39,bestCombo
 statLine 30,213,strings40,earned
 statLine 340,213,strings41,spent
 statLine 30,238,strings42,deployed
 statLine 340,238,strings43,upgrades
 boxx 18,265,604,2,5
 mov itemPos,0
 mov rowPos,278
resLoop:
 mov bx,itemPos
 shl bx,1
 mov ax,killTable[bx]
 mov tempValue,ax
 groupText 30,rowPos,enemyTxtList,byte ptr itemPos,15
 val 190,rowPos,tempValue,9
 mov bx,itemPos
 add bx,4
 mov ax,bx
 shl bx,1
 mov dx,killTable[bx]
 mov tempValue,dx
 shl ax,1
 mov bx,ax
 mov si,enemyTxtList[bx]
 mov ax,340
 mov dx,rowPos
 mov bl,15
 call printText
 val 500,rowPos,tempValue,9
 inc itemPos
 add rowPos,24
 cmp itemPos,4
 jb resLoop
 cmp placeNum,0
 je resNo
 statLine 30,382,strings44,placeNum
 jmp resBest
resNo:
 txt 30,382,strings57,15
resBest:
 cmp isBest,1
 jne resOld
 txt 340,382,strings45,12
 jmp resSave
resOld:
 call category
 mov ax,highs[di]
 mov tempValue,ax
 statLine 340,382,strings18,tempValue
resSave:
 cmp saveError,0
 je resKeys
 txt 30,411,strings47,13
resKeys:
 txt 35,444,strings46,8
 jmp present
results endp
drawLanes proc near
 cmp wave,2
 jb dlEnd3
 mov ax,0
 mov dx,222
 mov cx,192
 mov bp,4
 mov bl,8
 call fillBox
 cmp wave,4
 jb dlEnd3
 mov dx,382
 mov cx,434
 call fillBox
 mov ax,430
 mov dx,353
 mov cx,4
 mov bp,32
 call fillBox
dlEnd3:
 ret
drawLanes endp
towerDecor proc near
 push ax
 push dx
 cmp levels[di],1
 jne tdDisable
 mov bl,12
 mov cx,12
 mov bp,3
 add ax,10
 call fillBox
 add dx,4
 call fillBox
tdDisable:
 cmp disabled[di],0
 je tdBuild
 mov ax,tx
 mov dx,ty
 add dx,14
 mov cx,32
 mov bp,4
 mov bl,13
 call fillBox
tdBuild:
 cmp buildFx[di],0
 je tdEnd
 mov ax,tx
 mov dx,ty
 xor bx,bx
 mov bl,buildFx[di]
 shl bx,1
 shl bx,1
 shl bx,1
 dec bx
 add dx,bx
 mov cx,32
 mov bp,1
 mov bl,9
 call fillBox
tdEnd:
 pop dx
 pop ax
 ret
towerDecor endp

feedback proc near
 xor si,si
fbEnemies:
 cmp si,spawned
 jae fbPreview
 cmp hitFx[si],0
 je fbNext
 push si
 mov ax,ex[si]
 cmp ax,576
 jbe fbIn
 mov ax,576
fbIn:
 mov dx,ey[si]
 sub dx,16
 cmp life[si],0
 jne fbNumber
 add dx,28
 add ax,14
 mov bl,12
 mov cx,4
 mov bp,4
 call fillBox
 sub ax,10
 sub dx,7
 call fillBox
 add ax,20
 add dx,16
 call fillBox
 jmp fbPop
fbNumber:
 cmp critFx[si],0
 je fbPlain
 mov si,offset strings51
 mov bl,12
 call printText
 jmp fbPop
fbPlain:
 mov bp,hitDmg[si]
 mov bl,9
 call number
fbPop:
 pop si
fbNext:
 add si,2
 jmp fbEnemies
fbPreview:
 call findTower
 jc fbEnd
 mov al,cursor
 call cellXY
 mov tx,ax
 mov ty,dx
 xor bx,bx
 mov bl,towerType[di]
 dec bx
 shl bx,1
 mov ax,radii[bx]
 cmp levels[di],0
 je fbRange
 add ax,9
fbRange:
 mov previewRadius,ax
 call halo
 mov previewRadius,0
fbEnd:
 ret
feedback endp

lockedSlot proc near
 push ax
 push dx
 push di
 mov ax,di
 cmp al,available
 pop di
 pop dx
 pop ax
 jbe lsEnd
 push ax
 push dx
 push di
 push bp
 sub dx,4
 mov cx,116
 mov bp,39
 mov bl,2
 call fillBox
 add ax,30
 add dx,12
 mov si,offset strings53
 mov bl,15
 call printText
 pop bp
 pop di
 pop dx
 pop ax
lsEnd:
 ret
lockedSlot endp

hudMessage proc near
 boxx 394,10,70,16,2
 val 397,11,wave,12
 mov ax,elapsed
 call formatTime
 boxx 300,54,340,24,0
 txt 226,60,clockText,15
 cmp refundLife,0
 je hmBoss
 txt 312,60,strings50,11
 val 410,60,refund,12
 ret
hmBoss:
 cmp moving,255
 je hmStatus
 txt 312,60,strings21,12
 ret
hmStatus:
 cmp status,0
 je hmPlay
 groupText 312,60,hintTxtList,status,13
 ret
hmPlay:
 cmp playState,0
 jne hmLive
 cmp achievement,0
 jne hmCombo
 txt 312,60,hintTxt0,11
 ret
hmLive:
 mov si,bossSlot
 cmp si,192
 jae hmEvent
 cmp life[si],0
 je hmEvent
 groupText 306,60,phaseTxtList,bossStage,13
 boxx 412,62,212,10,28
 mov si,bossSlot
 mov ax,life[si]
 mov cx,212
 mul cx
 div maxLife[si]
 mov cx,ax
 mov ax,412
 mov dx,62
 mov bp,10
 mov bl,13
 call fillBox
 ret
hmEvent:
 cmp hp,30
 ja hmCombo
 txt 312,60,strings48,13
 ret
hmCombo:
 cmp notice,0
 je hmOrdinary
 cmp achievement,0
 je hmStreak
 mov al,achievement
 dec al
 mov byte ptr tempValue,al
 groupText 312,60,badgeTxtList,byte ptr tempValue,12
 ret
hmStreak:
 txt 312,60,strings49,12
 val 405,60,combo,11
 ret
hmOrdinary:
 groupText 312,60,evtTxtList,activeEvent,9
 ret
hudMessage endp
gameOverlay proc near
 cmp playState,2
 jne goSell
 boxx 154,195,332,54,3
 txt 191,214,strings29,12
 ret
goSell:
 cmp dialog,0
 je goInfo
 boxx 150,169,340,110,3
 txt 190,190,strings22,9
 val 330,190,refund,12
 txt 190,235,strings23,8
 ret
goInfo:
 cmp inspect,0
 je goBanner
 call findTower
 jnc goStats
 txt 200,200,hintTxt5,12
 ret
goStats:
 mov itemPos,di
 boxx 147,136,346,186,3
 txt 190,152,strings24,12
 mov di,itemPos
 xor ax,ax
 mov al,levels[di]
 inc ax
 mov tempValue,ax
 statLine 184,184,strings25,tempValue
 mov di,itemPos
 xor ax,ax
 mov al,towerKills[di]
 mov tempValue,ax
 statLine 184,211,strings26,tempValue
 mov di,itemPos
 xor bx,bx
 mov bl,towerType[di]
 dec bx
 shl bx,1
 mov ax,radii[bx]
 mov dx,damage[bx]
 cmp levels[di],0
 je goValues
 add ax,9
 shl dx,1
goValues:
 mov tempValue,ax
 mov rowPos,dx
 statLine 184,238,strings27,tempValue
 statLine 184,265,strings28,rowPos
 ret
goBanner:
 cmp banner,0
 je goBoss
 mov ax,96
 cmp shakeOn,0
 je goStill
 test banner,1
 jz goStill
 add ax,3
goStill:
 mov dx,193
 mov cx,448
 mov bp,78
 mov bl,3
 call fillBox
 txt 128,207,strings20,8
 val 193,207,wave,12
 mov ax,wave
 cmp ax,5
 jbe goWave
 mov ax,6
goWave:
 dec ax
 mov byte ptr tempValue,al
 groupText 274,207,waveTxtList,byte ptr tempValue,9
 mov si,offset strings64
 cmp wave,1
 je goHint
 mov si,offset strings61
 cmp wave,2
 je goHint
 mov si,offset strings59
 cmp wave,4
 jne goMore
 mov si,offset strings62
 cmp enhanced,1
 jne goHint
 mov si,offset strings65
 jmp goHint
goMore:
 cmp enhanced,1
 jne goFinal
 cmp wave,3
 jne goFinal
 mov si,offset strings60
goFinal:
 cmp bossPending,1
 jne goHint
 mov si,offset strings63
goHint:
 mov ax,155
 mov dx,240
 mov bl,11
 call printText
 ret
goBoss:
 cmp phaseWarn,0
 je goEnd
 groupText 303,88,phaseTxtList,bossStage,12
goEnd:
 ret
gameOverlay endp

fireworks proc near
 mov ax,75
 call burst
 mov ax,559
 call burst
 ret
fireworks endp
burst proc near
 mov tx,ax
 mov ty,21
 mov ax,uiTick
 and ax,15
 add ax,14
 mov previewRadius,ax
 mov di,31
 mov al,towerType[di]
 push ax
 mov towerType[di],5
 ; Decorative burst uses the same radial lookup as sensors.
 xor si,si
burstLoop:
 mov al,circleX[si]
 cbw
 imul previewRadius
 mov cl,5
 sar ax,cl
 add ax,tx
 push ax
 mov al,circleY[si]
 cbw
 imul previewRadius
 sar ax,cl
 add ax,36
 mov dx,ax
 pop ax
 mov bl,12
 mov cx,2
 mov bp,2
 call fillBox
 add si,2
 cmp si,32
 jb burstLoop
 pop ax
 mov towerType[di],al
 mov previewRadius,0
 ret
burst endp
