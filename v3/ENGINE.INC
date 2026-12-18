; Route and wave construction. Each primary route has two reserved approaches.
loadRoute proc near
 xor bx,bx
 mov bl,mapId
 shl bx,1
 mov si,mapPtrs[bx]
 xor ax,ax
 lodsb
 mov pathLen,ax
 dec ax
 mov cl,5
 shl ax,cl
 mov pathEnd,ax
 xor ax,ax
 lodsb
 shl ax,cl
 mov joinDist,ax
 push ds
 pop es
 mov di,offset path
 mov cx,pathLen
 rep movsb
 ret
loadRoute endp
branchGate proc near
 mov ax,ty
 cmp wave,2
 jb bgDone
 cmp tx,192
 jae bgThird
 sub ax,208
 jns bgAbs
 neg ax
bgAbs:
 cmp ax,nearest
 jae bgThird
 mov nearest,ax
 mov al,cursor
 xor ah,ah
 mov bl,20
 div bl
 add ah,80
 mov closestCell,ah
bgThird:
 cmp wave,4
 jb bgDone
 cmp tx,448
 jae bgDone
 cmp ty,336
 jne bgDone
 cmp nearest,32
 jbe bgDone
 mov nearest,32
 mov al,cursor
 add al,20
 mov closestCell,al
bgDone:
 ret
branchGate endp

newWave proc near
 push ds
 pop es
 xor ax,ax
 mov di,offset waveStart
 mov cx,offset waveEnd-offset waveStart
 rep stosb
 mov di,offset life
 mov cx,offset resetEnd-offset life
 rep stosb
 mov di,offset delayLeft
 mov cx,96
 rep stosb
 mov di,offset disabled
 mov cx,64
 rep stosb
 mov playState,0
 mov status,0
 mov spawned,0
 mov waitSpawn,0
 mov ticks,0
 mov bossSlot,0ffffh
 mov undoSlot,255
 mov moving,255
 mov inspect,0
 mov dialog,0
 mov banner,14
 mov ax,hp
 mov waveHP,ax
 mov available,2
 cmp wave,2
 jb nwQty
 mov available,3
 cmp enhanced,0
 je nwQty
 cmp wave,3
 jb nwQty
 mov available,4
 cmp wave,4
 jb nwQty
 mov available,5
nwQty:
 mov ax,wave
 cmp ax,14
 jbe nwCap
 mov ax,14
nwCap:
 shl ax,1
 add ax,4
 xor bx,bx
 mov bl,difficulty
 shl bx,1
 mul scaleCount[bx]
 add ax,50
 adc dx,0
 mov cx,100
 div cx
 mov remaining,ax
 mov ax,wave
 xor dx,dx
 mov cx,5
 div cx
 or dx,dx
 jnz nwEvent
 cmp survival,1
 je nwBoss
 cmp enhanced,1
 jne nwEvent
nwBoss:
 mov bossPending,1
nwEvent:
 cmp wave,1
 je nwDone
 mov ax,wave
 mov bl,mapId
 xor bh,bh
 add ax,bx
 ; Reproducible event rotation for ranked competition.
 xor dx,dx
 mov bx,6
 div bx
 inc dl
 mov eventId,dl
nwDone:
 call beep
 ret
newWave endp

award proc near
 add credits,ax
 jnc awEarn
 mov credits,65535
awEarn:
 add earned,ax
 jnc awDone
 mov earned,65535
awDone:
 ret
award endp
points proc near
 add score,ax
 jnc ptsDone
 mov score,65535
ptsDone:
 ret
points endp

events proc near
 cmp phaseWarn,0
 je evtCheck
 dec phaseWarn
evtCheck:
 cmp eventTime,0
 je evtStart
 dec eventTime
 jnz evtDone
 mov activeEvent,0
 ret
evtStart:
 cmp ticks,45
 jne evtDone
 mov al,eventId
 mov activeEvent,al
 mov eventTime,45
 cmp al,2
 jne evtJam
 mov ax,150
 call award
evtJam:
 cmp activeEvent,3
 jne evtAdds
 cmp towerCount,0
 je evtDone
 mov disabled[0],20
evtAdds:
 cmp activeEvent,4
 jne evtPatch
 add addsLeft,3
evtPatch:
 cmp activeEvent,5
 jne evtDone
 add hp,10
 cmp hp,100
 jbe evtDone
 mov hp,100
evtDone:
 ret
events endp

; Spawn fixed-size records, including children and reinforcements.
spawner proc near
 cmp waitSpawn,0
 je spCheck
 dec waitSpawn
 ret
spCheck:
 cmp spawned,192
 jae spFull
 cmp addsLeft,0
 je spRegular
 dec addsLeft
 mov al,1
 jmp spPlace
spFull:
 mov addsLeft,0
 mov remaining,0
 ret
spRegular:
 cmp remaining,0
 je spDone
 dec remaining
 jnz spMix
 cmp bossPending,1
 jne spMix
 mov al,5
 mov bx,spawned
 mov bossSlot,bx
 mov bossStage,1
 mov phaseWarn,18
 jmp spPlace
spMix:
 mov bx,spawned
 shr bx,1
 and bx,7
 mov al,1
 cmp wave,1
 je spPlace
 mov al,stdTypes[bx]
 cmp wave,2
 jne spLater
 and bl,1
 mov al,bl
 inc al
 jmp spPlace
spLater:
 cmp enhanced,1
 jne spPlace
 mov al,advTypes[bx]
 cmp wave,4
 jae spPlace
 cmp al,6
 jb spPlace
 mov al,1
spPlace:
 mov si,spawned
 mov bx,si
 shr bx,1
 mov kinds[bx],al
 cmp al,5
 je spLife
 cmp wave,2
 jb spLife
 mov ax,bx
 xor dx,dx
 mov cx,2
 cmp wave,4
 jb spDiv
 inc cx
spDiv:
 div cx
 mov lane[si],dx
spLife:
 call kindOffset
 xor bx,bx
 mov bl,difficulty
 shl bx,1
 mov ax,ds:health[bp]
 mul scaleHP[bx]
 mov cx,100
 div cx
 cmp bp,8
 jne spScale
 mov ax,bossHealth[bx]
spScale:
 cmp wave,5
 jbe spReady
 mov cx,wave
 sub cx,5
 cmp cx,500
 jbe spFactor
 mov cx,500
spFactor:
 mov dx,ax
 shr dx,1
 shr dx,1
 push ax
 mov ax,dx
 mul cx
 pop cx
 or dx,dx
 jnz spMax
 add ax,cx
 jc spMax
 cmp ax,30000
 jbe spReady
spMax:
 mov ax,30000
spReady:
 mov life[si],ax
 mov maxLife[si],ax
 add spawned,2
 mov waitSpawn,14
 cmp wave,3
 jb spDone
 mov waitSpawn,10
 test spawned,6
 jnz spDone
 mov waitSpawn,4
spDone:
 ret
spawner endp

; Four boss phases are latched, so reinforcements only arrive once.
moveRate proc near
 cmp bp,8
 jne mrRegen
 mov ax,life[si]
 mov cx,100
 mul cx
 div maxLife[si]
 cmp ax,75
 ja mrRegen
 cmp bossStage,1
 jne mrHalf
 mov bossStage,2
 mov addsLeft,3
 mov phaseWarn,18
mrHalf:
 cmp ax,50
 ja mrRegen
 cmp bossStage,2
 jne mrRage
 mov bossStage,3
 mov phaseWarn,18
 call jamNearby
mrRage:
 cmp ax,25
 ja mrRegen
 cmp bossStage,3
 jne mrRegen
 mov bossStage,4
 mov phaseWarn,18
mrRegen:
 cmp bp,10
 jne mrCorrupt
 test ticks,7
 jnz mrCorrupt
 mov ax,life[si]
 cmp ax,maxLife[si]
 jae mrCorrupt
 inc life[si]
mrCorrupt:
 cmp bp,14
 jne mrSpeed
 test ticks,31
 jnz mrSpeed
 call jamNearby
mrSpeed:
 mov bx,bp
 shr bx,1
 mov al,speed[bx]
 xor ah,ah
 xor bx,bx
 mov bl,difficulty
 shl bx,1
 mul scaleSpeed[bx]
 add ax,50
 mov cx,100
 div cx
 cmp activeEvent,1
 jne mrGlitch
 inc ax
mrGlitch:
 cmp bp,12
 jne mrBoss
 test ticks,16
 jz mrBoss
 add ax,4
mrBoss:
 cmp bp,8
 jne mrSlow
 cmp bossStage,4
 jne mrSlow
 add ax,2
mrSlow:
 cmp slow[si],0
 je mrEnd
 dec slow[si]
 shr ax,1
 jnz mrEnd
 inc ax
mrEnd:
 ret
moveRate endp
jamNearby proc near
 push ax
 push di
 xor di,di
jamLoop:
 cmp di,towerCount
 jae jamEnd
 mov al,towerCell[di]
 call cellXY
 sub ax,ex[si]
 add ax,96
 cmp ax,192
 ja jamNext
 sub dx,ey[si]
 add dx,96
 cmp dx,192
 ja jamNext
 mov disabled[di],16
jamNext:
 inc di
 jmp jamLoop
jamEnd:
 pop di
 pop ax
 ret
jamNearby endp

hitPower proc near
 mov ax,damage[bx]
 cmp levels[di],0
 je hitType
 shl ax,1
hitType:
 push ax
 call kindOffset
 pop ax
 cmp bp,0
 jne hitArmor
 cmp towerType[di],2
 jne hitArmor
 add ax,2
hitArmor:
 cmp bp,4
 je hitReduce
 cmp bp,8
 jne hitCrit
 cmp bossStage,1
 jne hitCrit
hitReduce:
 cmp towerType[di],3
 je hitCrit
 cmp ax,1
 jbe hitCrit
 dec ax
hitCrit:
 inc hitCount
 mov critFx[si],0
 test hitCount,7
 jnz hitRecord
 shl ax,1
 mov critFx[si],1
hitRecord:
 mov hitDmg[si],ax
 mov hitFx[si],4
 ret
hitPower endp

destroyEnemy proc near
 mov life[si],0
 call kindOffset
 mov ax,ds:pay[bp]
 call award
 shl ax,1
 call points
 inc totalKills
 inc ds:killTable[bp]
 inc towerKills[di]
 inc combo
 mov ax,combo
 cmp ax,bestCombo
 jbe deBonus
 mov bestCombo,ax
deBonus:
 xor dx,dx
 mov cx,3
 div cx
 or dx,dx
 jnz deSplit
 mov ax,50
 call points
 mov notice,9
deSplit:
 cmp bp,0
 jne deWorm
 cmp lifetime,65535
 je deWorm
 inc lifetime
deWorm:
 cmp bp,2
 jne deDone
 mov cx,2
deChild:
 cmp spawned,192
 jae deDone
 mov bx,spawned
 mov ax,travel[si]
 mov travel[bx],ax
 mov ax,lane[si]
 mov lane[bx],ax
 mov ax,ex[si]
 mov ex[bx],ax
 mov ax,ey[si]
 mov ey[bx],ax
 mov life[bx],9
 mov maxLife[bx],9
 mov slow[bx],cx
 shr bx,1
 mov kinds[bx],9
 add spawned,2
 loop deChild
deDone:
 ret
destroyEnemy endp

waveDone proc near
 inc wavesWon
 mov ax,100
 call award
 mov ax,200
 call points
 mov ax,hp
 cmp ax,waveHP
 jb wdBroken
 inc perfect
 mov ax,50
 call award
 mov ax,100
 call points
 jmp wdNext
wdBroken:
 mov perfect,0
wdNext:
 call earnAwards
 cmp survival,1
 je wdAdvance
 cmp wave,5
 jae wdWin
wdAdvance:
 cmp wave,65535
 je wdWin
 inc wave
 call newWave
 ret
wdWin:
 mov playState,3
 mov ax,2500
 call points
 call finishRun
 ret
waveDone endp
