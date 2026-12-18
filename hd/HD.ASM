; FIREWALL FORTRESS HD - isolated one-wave graphics lab
; 8086 DOS / VBE 101h, writable 64K bank A. Hardware-independent BIOS controls.
.8086
.model small
.stack 800h
.data
include FONT.INC
artName db 'HD.ART',0
badMsg db 'Need HD.ART, conventional RAM and VESA 101h with writable 64K window A.',13,10,'$'
okMsg db 'HD PASS 640x480 8bpp - combat victory loss restart pause and DOS return',13,10,'$'
failMsg db 'HD FAIL','$'
modeInfo db 256 dup(0)
palette db 768 dup(0)
sprites db 15616 dup(0)
rows dw 480 dup(0)
saved dw 320 dup(0)
gran dw 0
bankNum dw 0
handle dw 0
testing db 0
lastClock dw 0
curX dw 0
curY dw 0
inkColor db 0
spriteWidth dw 32
buf db '00000',0
bBuild db 'BUILD',0
bLive db 'LIVE',0
bPause db 'PAUSE',0
bWin db 'SECURED',0
bLoss db 'BREACH',0
bReady db 'PLACE TOWERS THEN SPACE',0
bBoss db 'BOSS',0
bBlocked db 'USE EMPTY GROUND',0
bMoney db 'LOW CREDITS',0
bEnd db 'R TO REPLAY',0
bActive db 'DEFEND THE SERVER',0
bPaused db 'P TO RESUME',0
stateNames dw offset bBuild,offset bLive,offset bPause,offset bWin,offset bLoss
path db 20,21,22,23,24,25,26,46,66,86,106,105,104,103,102,122,142,162,163,164
 db 165,166,167,168,169,170,171,172,173,153,133,113,93,73,74,75,76,77,78,79
cost dw 50,100,150,75,125
colors db 8,11,22,14,12
ranges dw 10000,9216,16384,22500,11664
damage dw 3,9,4,2,1
cool db 9,8,3,9,8
kinds db 1,1,2,3,1,4,2,3,1,2,4,3,5
health dw 22,17,48,26,320
speed db 4,6,3,5,3
pay dw 50,75,100,125,300
; Word indices into enemy arrays, at most thirteen active records.
resetStart label byte
playState db 0
cursor db 0
choice db 0
status db 0
hp dw 0
credits dw 0
score dw 0
ticks dw 0
spawned dw 0
waitSpawn dw 0
towerCount dw 0
towerCell db 32 dup(0)
towerType db 32 dup(0)
delayLeft db 32 dup(0)
flash db 32 dup(0)
aimAt db 32 dup(0)
gateCell db 32 dup(0)
life dw 13 dup(0)
travel dw 13 dup(0)
ex dw 13 dup(0)
ey dw 13 dup(0)
slow dw 13 dup(0)
reveal dw 13 dup(0)
resetEnd label byte
tx dw 0
ty dw 0
nearest dw 0
closestCell db 0
px dw 0
py dw 0
vx dw 0
vy dw 0
countdown dw 0
haloRadius dw 0
haloInk db 0
; Unit circle, signed offsets scaled by 32.
circleX db 32,31,30,27,23,18,12,6,0,-6,-12,-18,-23,-27,-30,-31
 db -32,-31,-30,-27,-23,-18,-12,-6,0,6,12,18,23,27,30,31
circleY db 0,6,12,18,23,27,30,31,32,31,30,27,23,18,12,6
 db 0,-6,-12,-18,-23,-27,-30,-31,-32,-31,-30,-27,-23,-18,-12,-6
; Each uninitialized segment is smaller than 64K.
.fardata? band0
pixels0 db 61440 dup(?)
.fardata? band1
pixels1 db 61440 dup(?)
.fardata? band2
pixels2 db 61440 dup(?)
.fardata? band3
pixels3 db 61440 dup(?)
.fardata? band4
pixels4 db 61440 dup(?)
.fardata? band5
pixels5 db 51200 dup(?)
.fardata? band6
pixels6 db 51200 dup(?)
.fardata? band7
pixels7 db 51200 dup(?)
.fardata? band8
pixels8 db 51200 dup(?)
.code
makeRows proc near
 mov di,offset rows
 mov ax,seg pixels0
 mov cx,96
map0:
 mov [di],ax
 add ax,40
 add di,2
 loop map0
 mov ax,seg pixels1
 mov cx,96
map1:
 mov [di],ax
 add ax,40
 add di,2
 loop map1
 mov ax,seg pixels2
 mov cx,96
map2:
 mov [di],ax
 add ax,40
 add di,2
 loop map2
 mov ax,seg pixels3
 mov cx,96
map3:
 mov [di],ax
 add ax,40
 add di,2
 loop map3
 mov ax,seg pixels4
 mov cx,96
map4:
 mov [di],ax
 add ax,40
 add di,2
 loop map4
 mov di,offset saved
 mov ax,seg pixels5
 mov cx,80
map5:
 mov [di],ax
 add ax,40
 add di,2
 loop map5
 mov ax,seg pixels6
 mov cx,80
map6:
 mov [di],ax
 add ax,40
 add di,2
 loop map6
 mov ax,seg pixels7
 mov cx,80
map7:
 mov [di],ax
 add ax,40
 add di,2
 loop map7
 mov ax,seg pixels8
 mov cx,80
map8:
 mov [di],ax
 add ax,40
 add di,2
 loop map8
 ret
makeRows endp
; Read exactly CX bytes to AX:DX.
readChunk proc near
 push ds
 mov bx,handle
 mov ds,ax
 mov ah,3fh
 int 21h
 pop ds
 jc rcBad
 cmp ax,cx
 jne rcBad
 clc
 ret
rcBad:
 stc
 ret
readChunk endp

initVideo proc near
 call makeRows
 mov ax,3d00h
 mov dx,offset artName
 int 21h
 jc ivBad
 mov handle,ax
 mov ax,ds
 mov dx,offset palette
 mov cx,768
 call readChunk
 jc ivBad
 xor si,si
ivRead:
 mov ax,rows[si]
 xor dx,dx
 mov cx,61440
 call readChunk
 jc ivBad
 add si,192
 cmp si,960
 jb ivRead
 mov ax,ds
 mov dx,offset sprites
 mov cx,15616
 call readChunk
 jc ivBad
 mov bx,handle
 mov ah,3eh
 int 21h
 xor bx,bx
ivSave:
 mov es,saved[bx]
 push ds
 mov ds,rows[bx+160]
 xor di,di
 xor si,si
 mov cx,320
 rep movsw
 pop ds
 add bx,2
 cmp bx,640
 jb ivSave
 push ds
 pop es
 mov ax,4f01h
 mov cx,101h
 mov di,offset modeInfo
 int 10h
 cmp ax,004fh
 jne ivBad
 test modeInfo[0],1
 jz ivBad
 mov al,modeInfo[2]
 and al,5
 cmp al,5
 jne ivBad
 cmp word ptr modeInfo[6],64
 jne ivBad
 cmp word ptr modeInfo[16],640
 jne ivBad
 cmp word ptr modeInfo[18],640
 jne ivBad
 cmp word ptr modeInfo[20],480
 jne ivBad
 cmp modeInfo[25],8
 jne ivBad
 mov cx,word ptr modeInfo[4]
 jcxz ivBad
 mov ax,64
 xor dx,dx
 div cx
 or dx,dx
 jnz ivBad
 mov gran,ax
 mov ax,4f02h
 mov bx,101h
 int 10h
 cmp ax,004fh
 jne ivBad
 mov dx,3c8h
 xor al,al
 out dx,al
 inc dx
 mov si,offset palette
 mov cx,768
ivPal:
 lodsb
 out dx,al
 loop ivPal
 clc
 ret
ivBad:
 stc
 ret
initVideo endp

; Publish the completed frame. Split scanlines
; at 64K boundaries, convert bank numbers to VBE granularity units.
selectBank proc near
 push bx
 push cx
 push di
 push si
 push bp
 push ds
 push es
 mov dx,bankNum
 xor bx,bx
 mov ax,4f05h
 int 10h
 cmp ax,004fh
 pop es
 pop ds
 pop bp
 pop si
 pop di
 pop cx
 pop bx
 jne fatal
 ret
selectBank endp
present proc near
 mov bankNum,0
 call selectBank
 mov es,word ptr modeInfo[8]
 xor bx,bx
 xor di,di
prRow:
 mov cx,640
 xor si,si
 mov ax,di
 add ax,640
 jnc prCopy
 neg ax
 add ax,640
 mov cx,ax
 push ds
 mov ds,rows[bx]
 shr cx,1
 rep movsw
 pop ds
 mov ax,gran
 add bankNum,ax
 call selectBank
 mov cx,640
 sub cx,si
prCopy:
 push ds
 mov ds,rows[bx]
 shr cx,1
 rep movsw
 pop ds
 add bx,2
 cmp bx,960
 jb prRow
 ret
present endp

; Draw solid rectangle AX=x DX=y CX=width BP=height BL=color.
fillBox proc near
 push ax
 push bx
 push cx
 push dx
 push si
 push di
 push bp
 mov si,dx
 shl si,1
 mov di,ax
 mov al,bl
fbRow:
 mov es,rows[si]
 push cx
 push di
 rep stosb
 pop di
 pop cx
 add si,2
 dec bp
 jnz fbRow
 pop bp
 pop di
 pop si
 pop dx
 pop cx
 pop bx
 pop ax
 ret
fillBox endp

; 32x32 transparent pixel art. AX,DX top left, BL one-based icon.
icon proc near
 push ax
 push bx
 push cx
 push dx
 push si
 push di
 push bp
 xor bh,bh
 dec bx
 mov cl,10
 shl bx,cl
 lea si,sprites[bx]
 mov di,ax
 mov bx,dx
 shl bx,1
 mov bp,32
 mov spriteWidth,32
 cmp si,offset sprites+9216
 jne icRow
 mov si,offset sprites+13312
 mov bp,48
 mov spriteWidth,48
 mov bx,dx
 sub bx,8
 shl bx,1
 cmp di,8
 jb icLeft
 sub di,8
 cmp di,592
 jbe icRow
 mov di,592
 jmp icRow
icLeft:
 xor di,di
icRow:
 mov es,rows[bx]
 mov cx,spriteWidth
 push di
icPixel:
 lodsb
 or al,al
 jz icSkip
 mov es:[di],al
icSkip:
 inc di
 loop icPixel
 pop di
 add bx,2
 dec bp
 jnz icRow
 pop bp
 pop di
 pop si
 pop dx
 pop cx
 pop bx
 pop ax
 ret
icon endp

; 2x bitmap lettering
printText proc near
 mov curX,ax
 mov curY,dx
 mov inkColor,bl
ptNext:
 lodsb
 or al,al
 jz ptDone
 cmp al,32
 je ptAdvance
 cmp al,'A'
 jae ptLetter
 sub al,'0'
 add al,26
 jmp ptGlyph
ptLetter:
 sub al,'A'
ptGlyph:
 xor ah,ah
 mov bl,7
 mul bl
 mov di,ax
 mov dx,curY
 mov bp,7
ptLine:
 mov bh,gfxFont[di]
 mov ax,curX
 mov cx,5
ptDot:
 test bh,16
 jz ptSkip
 push cx
 push bp
 mov bl,inkColor
 mov cx,2
 mov bp,2
 call fillBox
 pop bp
 pop cx
ptSkip:
 shl bh,1
 add ax,2
 loop ptDot
 inc di
 add dx,2
 dec bp
 jnz ptLine
ptAdvance:
 add curX,12
 jmp ptNext
ptDone:
 ret
printText endp
number proc near
 ; BP value, AX/DX origin, BL color
 push ax
 push dx
 push bx
 mov ax,bp
 mov di,offset buf+4
 mov cx,5
 mov bx,10
nuLoop:
 xor dx,dx
 div bx
 add dl,'0'
 mov [di],dl
 dec di
 loop nuLoop
 pop bx
 pop dx
 pop ax
 mov si,offset buf
 call printText
 ret
number endp

; AL cell -> AX, DX top left
cellXY proc near
 push bx
 push cx
 xor ah,ah
 mov bl,20
 div bl
 mov dl,al
 xor dh,dh
 mov al,ah
 xor ah,ah
 mov cl,5
 shl ax,cl
 shl dx,cl
 add dx,80
 pop cx
 pop bx
 ret
cellXY endp

reset proc near
 push ds
 pop es
 mov di,offset resetStart
 mov cx,offset resetEnd-offset resetStart
 xor al,al
 rep stosb
 mov hp,100
 mov credits,600
 mov cursor,45
 mov choice,2
 ret
reset endp

; Use Manhattan distance for placement and gate alignment.
deploy proc near
 mov status,1
 cmp towerCount,32
 jae dpDone
 mov di,towerCount
 mov al,cursor
 call cellXY
 mov tx,ax
 mov ty,dx
 mov nearest,0ffffh
 xor si,si
dpPath:
 mov al,path[si]
 cmp al,cursor
 je dpDone
 call cellXY
 sub ax,tx
 jns dpX
 neg ax
dpX:
 sub dx,ty
 jns dpY
 neg dx
dpY:
 add ax,dx
 cmp ax,nearest
 jae dpNext
 mov nearest,ax
 mov al,path[si]
 mov closestCell,al
dpNext:
 inc si
 cmp si,40
 jb dpPath
 cmp choice,1
 jne dpCheck
 cmp nearest,32
 ja dpDone
dpCheck:
 xor si,si
dpScan:
 cmp si,di
 jae dpPay
 mov al,towerCell[si]
 cmp al,cursor
 je dpDone
 inc si
 jmp dpScan
dpPay:
 mov status,2
 xor bx,bx
 mov bl,choice
 dec bx
 shl bx,1
 mov ax,cost[bx]
 cmp credits,ax
 jb dpDone
 sub credits,ax
 mov al,cursor
 mov towerCell[di],al
 mov al,choice
 mov towerType[di],al
 mov al,closestCell
 mov gateCell[di],al
 inc towerCount
 mov status,0
dpDone:
 ret
deploy endp
; SI is twice the enemy index. BP returns twice the type index.
kindOffset proc near
 mov bx,si
 shr bx,1
 mov bl,kinds[bx]
 xor bh,bh
 dec bx
 shl bx,1
 mov bp,bx
 ret
kindOffset endp

; Interpolate along the 40-tile path using pixel travel distance.
setPosition proc near
 mov bx,travel[si]
 mov cx,bx
 and cx,31
 push cx
 mov cl,5
 shr bx,cl
 pop cx
 mov al,path[bx]
 call cellXY
 push ax
 mov al,path[bx+1]
 sub al,path[bx]
 cmp al,20
 je posDown
 cmp al,-20
 je posUp
 cmp al,1
 je posRight
 neg cx
posRight:
 pop ax
 add ax,cx
 jmp posOut
posDown:
 add dx,cx
 jmp posVertical
posUp:
 sub dx,cx
posVertical:
 pop ax
posOut:
 mov ex[si],ax
 mov ey[si],dx
 ret
setPosition endp

stepGame proc near
 cmp playState,1
 jne sgEnd
 inc ticks
 cmp spawned,26
 jae sgMove
 cmp waitSpawn,0
 je sgSpawn
 dec waitSpawn
 jmp sgMove
sgSpawn:
 mov si,spawned
 call kindOffset
 mov ax,ds:health[bp]
 mov life[si],ax
 add spawned,2
 mov waitSpawn,20
sgMove:
 xor si,si
sgWalk:
 cmp si,spawned
 jae sgAttack
 cmp life[si],0
 je sgNext
 call kindOffset
 mov bx,bp
 shr bx,1
 mov al,speed[bx]
 xor ah,ah
 cmp slow[si],0
 je sgAdvance
 dec slow[si]
 shr ax,1
sgAdvance:
 add travel[si],ax
 cmp travel[si],1248
 jb sgPosition
 mov life[si],0
 cmp bp,8
 je sgLost
 cmp hp,15
 jbe sgLost
 sub hp,15
 jmp sgNext
sgPosition:
 call setPosition
sgNext:
 add si,2
 jmp sgWalk
sgLost:
 mov hp,0
 mov playState,4
 ret
sgAttack:
 xor di,di
sgTower:
 cmp di,towerCount
 jae sgCheck
 cmp flash[di],0
 je sgCool
 dec flash[di]
sgCool:
 cmp delayLeft[di],0
 je sgAim
 dec delayLeft[di]
 jmp sgTowerNext
sgAim:
 mov al,towerCell[di]
 call cellXY
 mov tx,ax
 mov ty,dx
 xor si,si
sgTarget:
 cmp si,spawned
 jae sgTowerNext
 cmp life[si],0
 je sgSkip
 mov ax,ex[si]
 sub ax,tx
 cmp ax,-150
 jl sgSkip
 cmp ax,150
 jg sgSkip
 imul ax
 mov cx,ax
 mov ax,ey[si]
 sub ax,ty
 cmp ax,-150
 jl sgSkip
 cmp ax,150
 jg sgSkip
 imul ax
 add cx,ax
 xor bx,bx
 mov bl,towerType[di]
 dec bx
 shl bx,1
 cmp cx,ranges[bx]
 ja sgSkip
 cmp bx,6
 jne sgOther
 mov reveal[si],1
 jmp sgHit
sgOther:
 call kindOffset
 cmp bp,6
 jne sgHit
 cmp reveal[si],0
 je sgSkip
sgHit:
 xor bx,bx
 mov bl,towerType[di]
 dec bx
 mov al,cool[bx]
 mov delayLeft[di],al
 mov flash[di],3
 mov ax,si
 mov aimAt[di],al
 shl bx,1
 cmp bx,8
 jne sgGate
 mov slow[si],16
 jmp sgDamage
sgGate:
 cmp bx,0
 jne sgDamage
 mov slow[si],5
sgDamage:
 mov ax,damage[bx]
 cmp life[si],ax
 jbe sgKill
 sub life[si],ax
 jmp sgTowerNext
sgKill:
 mov life[si],0
 call kindOffset
 mov ax,ds:pay[bp]
 add credits,ax
 shl ax,1
 add score,ax
 jmp sgTowerNext
sgSkip:
 add si,2
 jmp sgTarget
sgTowerNext:
 inc di
 jmp sgTower
sgCheck:
 cmp spawned,26
 jb sgEnd
 xor si,si
sgAlive:
 cmp life[si],0
 jne sgEnd
 add si,2
 cmp si,26
 jb sgAlive
 mov playState,3
sgEnd:
 ret
stepGame endp

; Render actual tower hits as sampled beams, with moving IPS tracers.
beam proc near
 mov ax,tx
 add ax,15
 mov px,ax
 mov dx,ty
 add dx,15
 mov py,dx
 xor bx,bx
 mov bl,aimAt[di]
 mov ax,ex[bx]
 sub ax,tx
 mov vx,ax
 mov ax,ey[bx]
 sub ax,ty
 mov vy,ax
 mov countdown,128
bmNext:
 mov ax,vx
 imul countdown
 mov cl,7
 sar ax,cl
 add ax,px
 push ax
 mov ax,vy
 imul countdown
 sar ax,cl
 add ax,py
 mov dx,ax
 pop ax
 xor bx,bx
 mov bl,towerType[di]
 cmp bl,3
 jne bmSolid
 mov cx,countdown
 add cx,ticks
 test cx,8
 jnz bmSkip
bmSolid:
 cmp bl,2
 jne bmColor
 push bx
 dec ax
 dec dx
 mov bl,17
 mov cx,4
 mov bp,4
 call fillBox
 inc ax
 inc dx
 pop bx
bmColor:
 mov bl,colors[bx-1]
 mov cx,2
 mov bp,2
 call fillBox
bmSkip:
 dec countdown
 jnz bmNext
 ret
beam endp

; Animated radial pulse for sensors and decoys, clipped to the board.
halo proc near
 push si
 mov ax,ticks
 and ax,15
 add ax,18
 mov haloRadius,ax
 xor bx,bx
 mov bl,towerType[di]
 mov al,colors[bx-1]
 mov haloInk,al
 xor si,si
hlPoint:
 mov al,circleX[si]
 cbw
 imul haloRadius
 mov cl,5
 sar ax,cl
 add ax,tx
 add ax,15
 cmp ax,638
 ja hlNext
 push ax
 mov al,circleY[si]
 cbw
 imul haloRadius
 sar ax,cl
 add ax,ty
 add ax,15
 mov dx,ax
 pop ax
 cmp dx,80
 jb hlNext
 cmp dx,398
 ja hlNext
 mov bl,haloInk
 mov bp,2
 mov cx,2
 call fillBox
hlNext:
 inc si
 cmp si,32
 jb hlPoint
 pop si
 ret
halo endp

draw proc near
 xor bx,bx
drRestore:
 mov es,rows[bx+160]
 push ds
 mov ds,saved[bx]
 xor di,di
 xor si,si
 mov cx,320
 rep movsw
 pop ds
 add bx,2
 cmp bx,640
 jb drRestore
 ; Animated signal lights follow the route.
 xor si,si
drLights:
 mov al,path[si]
 call cellXY
 add ax,15
 add dx,15
 mov bx,ticks
 shr bx,1
 sub bx,si
 and bx,3
 jnz drLightNext
 mov bl,8
 mov cx,2
 mov bp,2
 call fillBox
drLightNext:
 inc si
 cmp si,39
 jb drLights
 mov ax,608
 mov dx,176
 mov bl,11
 cmp hp,60
 ja drServer
 inc bl
 cmp hp,30
 ja drServer
 inc bl
drServer:
 call icon
 xor di,di
drTowers:
 cmp di,towerCount
 jae drEnemies
 mov al,towerCell[di]
 call cellXY
 mov tx,ax
 mov ty,dx
 mov bl,towerType[di]
 call icon
 cmp towerType[di],1
 jne drFire
 mov al,gateCell[di]
 call cellXY
 mov bl,8
 mov cx,3
 mov bp,32
 cmp ax,tx
 je drVert
 mov cx,32
 mov bp,3
 add dx,14
 jmp drGate
drVert:
 add ax,14
drGate:
 call fillBox
drFire:
 cmp towerType[di],4
 jb drHit
 call halo
drHit:
 cmp flash[di],0
 je drNextTower
 call beam
drNextTower:
 inc di
 jmp drTowers
drEnemies:
 xor si,si
drEnemy:
 cmp si,spawned
 jae drCursor
 cmp life[si],0
 je drNextEnemy
 call kindOffset
 mov bx,bp
 shr bx,1
 add bl,6
 mov ax,ex[si]
 mov dx,ey[si]
 call icon
 cmp bp,8
 jne drBarPos
 sub dx,8
drBarPos:
 add ax,2
 sub dx,3
 push bp
 mov bp,3
 mov bl,28
 mov cx,28
 call fillBox
 pop bp
 mov ax,life[si]
 mov cx,28
 mul cx
 div word ptr ds:health[bp]
 mov cx,ax
 jcxz drNextEnemy
 mov ax,ex[si]
 add ax,2
 mov dx,ey[si]
 cmp bp,8
 jne drLifePos
 sub dx,8
drLifePos:
 sub dx,3
 mov bl,11
 cmp cx,12
 ja drLife
 mov bl,13
drLife:
 mov bp,3
 call fillBox
drNextEnemy:
 add si,2
 jmp drEnemy
drCursor:
 mov al,cursor
 call cellXY
 mov bl,12
 mov bp,2
 mov cx,32
 call fillBox
 add dx,30
 call fillBox
 sub dx,30
 mov bp,32
 mov cx,2
 call fillBox
 add ax,30
 call fillBox
 ; HUD fields are redrawn into RAM, never cleared on screen.
 mov ax,10
 mov dx,26
 mov bl,2
 mov bp,19
 mov cx,134
 call fillBox
 mov ax,159
 mov cx,164
 call fillBox
 mov ax,340
 mov cx,130
 call fillBox
 mov ax,490
 mov cx,134
 call fillBox
 mov ax,20
 mov dx,28
 mov bp,score
 mov bl,12
 call number
 mov ax,495
 mov dx,28
 mov bp,credits
 mov bl,12
 call number
 mov ax,166
 mov dx,28
 mov cx,6
 mov bp,14
 xor di,di
drHP:
 mov bl,4
 cmp di,hp
 jae drSegment
 mov bl,11
 cmp hp,60
 ja drSegment
 mov bl,12
 cmp hp,30
 ja drSegment
 mov bl,13
drSegment:
 call fillBox
 add ax,8
 add di,5
 cmp di,100
 jb drHP
 xor bx,bx
 mov bl,playState
 shl bx,1
 mov si,stateNames[bx]
 mov ax,346
 mov dx,28
 mov bl,9
 call printText
 mov ax,280
 mov dx,54
 mov cx,360
 mov bp,24
 mov bl,0
 call fillBox
 mov si,offset bReady
 cmp playState,0
 je drStatus
 mov si,offset bPaused
 cmp playState,2
 je drMessage
 mov si,offset bEnd
 cmp playState,3
 jae drMessage
 mov si,offset bActive
 cmp life[24],0
 je drStatus
 mov ax,382
 mov dx,62
 mov cx,238
 mov bp,9
 mov bl,28
 call fillBox
 mov ax,life[24]
 mov cx,238
 mul cx
 mov bx,320
 div bx
 mov cx,ax
 mov ax,382
 mov dx,62
 mov bl,13
 call fillBox
 mov si,offset bBoss
 jmp drMessage
drStatus:
 cmp status,0
 je drMessage
 mov si,offset bBlocked
 cmp status,1
 je drMessage
 mov si,offset bMoney
drMessage:
 mov ax,300
 mov dx,59
 mov bl,9
 call printText
 mov ax,9
 mov dx,412
 mov di,1
drSlots:
 mov bx,di
 call icon
 mov bl,0
 xor cx,cx
 mov cl,choice
 cmp cx,di
 jne drBar
 mov bl,12
drBar:
 add dx,38
 mov cx,116
 mov bp,3
 call fillBox
 sub dx,38
 add ax,126
 inc di
 cmp di,6
 jb drSlots
 call present
 ret
draw endp

; BIOS keyboard dispatcher. Run simulation only in playState 1.
keyInput proc near
 cmp al,27
 je quit
 and al,0dfh
 cmp al,'R'
 je reset
 cmp al,'P'
 jne keyOther
 cmp playState,1
 jne keyResume
 mov playState,2
 ret
keyResume:
 cmp playState,2
 jne keyDone
 mov playState,1
 ret
keyOther:
 cmp playState,2
 jae keyDone
 mov status,0
 cmp al,0
 jne keyCmd
 cmp ah,39h
 jne keyArrow
 mov playState,1
 ret
keyCmd:
 cmp al,13
 je deploy
 cmp al,11h
 jb keyDone
 cmp al,15h
 ja keyDone
 sub al,10h
 mov choice,al
 ret
keyArrow:
 mov al,cursor
 xor ah,ah
 mov bl,20
 div bl
 mov bl,ah
 mov ah,scanCode
 cmp ah,4bh
 jne keyRight
 or bl,bl
 jz keyDone
 dec cursor
 ret
keyRight:
 cmp ah,4dh
 jne keyUp
 cmp bl,19
 jae keyDone
 inc cursor
 ret
keyUp:
 cmp ah,48h
 jne keyDown
 cmp cursor,20
 jb keyDone
 sub cursor,20
 ret
keyDown:
 cmp ah,50h
 jne keyDone
 cmp cursor,180
 jae keyDone
 add cursor,20
keyDone:
 ret
keyInput endp
.data
scanCode db 0
capBeam db 'BEAM.RAW',0
capBuild db 'BUILD.RAW',0
capAction db 'ACTION.RAW',0
capBoss db 'BOSS.RAW',0
capWin db 'WIN.RAW',0
capLoss db 'LOSS.RAW',0
strategy db 2,45,1,3,3,107,4,64,2,67,5,105+20,0
extra db 3,92,2,174,3,112,2,154,3,94,3,114,0
.code
; Test capture reads the real display via the VBE bank window.
capture proc near
 mov ah,3ch
 xor cx,cx
 int 21h
 jc failTest
 mov handle,ax
 mov bankNum,0
 xor bp,bp
capBank:
 call selectBank
 mov bx,handle
 mov cx,32768
 cmp bp,4
 jne capFirst
 mov cx,22528
capFirst:
 xor dx,dx
 call writeVideo
 mov dx,32768
 cmp bp,4
 jne capSecond
 mov cx,22528
 mov dx,22528
capSecond:
 call writeVideo
 mov ax,gran
 add bankNum,ax
 inc bp
 cmp bp,5
 jb capBank
 mov bx,handle
 mov ah,3eh
 int 21h
 jc failTest
 ret
capture endp
writeVideo proc near
 push ds
 mov ds,word ptr modeInfo[8]
 mov ah,40h
 int 21h
 pop ds
 jc failTest
 cmp ax,cx
 jne failTest
 ret
writeVideo endp
buyTest proc near
 lodsb
 or al,al
 jz btEnd
 mov choice,al
 lodsb
 mov cursor,al
 push si
 call deploy
 pop si
 jmp buyTest
btEnd:
 ret
buyTest endp
selfTest proc near
 mov si,offset strategy
 call buyTest
 cmp towerCount,6
 jne failTest
 mov cursor,48
 call draw
 mov dx,offset capBuild
 call capture
 mov ax,3920h
 call keyInput
 mov al,'P'
 call keyInput
 call stepGame
 cmp ticks,0
 jne failTest
 mov al,'P'
 call keyInput
stWave:
 call stepGame
 cmp ticks,26
 jne stLater
 call draw
 mov dx,offset capBeam
 call capture
stLater:
 cmp ticks,150
 jne stExtra
 call draw
 mov dx,offset capAction
 call capture
stExtra:
 cmp ticks,245
 jne stBoss
 mov si,offset extra
 call buyTest
stBoss:
 cmp ticks,312
 jne stCheck
 call draw
 mov dx,offset capBoss
 call capture
stCheck:
 cmp ticks,2000
 ja failTest
 cmp playState,1
 je stWave
 call draw
 mov dx,offset capWin
 call capture
 cmp playState,3
 jne failTest
 mov al,'R'
 call keyInput
 cmp towerCount,0
 jne failTest
 cmp credits,600
 jne failTest
 mov playState,1
stEmpty:
 call stepGame
 cmp playState,1
 je stEmpty
 cmp playState,4
 jne failTest
 call draw
 mov dx,offset capLoss
 call capture
 mov dx,offset okMsg
 jmp report
selfTest endp
main proc
 cld
 mov ax,@data
 mov ds,ax
 cmp byte ptr es:[80h],0
 je startHD
 mov testing,1
startHD:
 call initVideo
 jc fatal
 call reset
 cmp testing,1
 je selfTest
paint:
 call draw
 xor ah,ah
 int 1ah
 mov lastClock,dx
poll:
 mov ah,1
 int 16h
 jz timing
 xor ah,ah
 int 16h
 mov scanCode,ah
 mov bl,playState
 push bx
 call keyInput
 pop bx
 cmp playState,1
 jne keyPaint
 cmp bl,1
 jne paint
keyPaint:
 call draw
timing:
 cmp playState,1
 jne poll
 xor ah,ah
 int 1ah
 sub dx,lastClock
 cmp dx,2
 jb poll
 add lastClock,2
 cmp dx,8
 jb onTime
 add lastClock,dx
 sub lastClock,2
onTime:
 call stepGame
 call draw
 jmp poll
main endp
fatal:
 mov dx,offset badMsg
 jmp report
failTest:
 mov dx,offset failMsg
report:
 push dx
 mov ax,3
 int 10h
 pop dx
 mov ah,9
 int 21h
 mov ax,4c00h
 cmp dx,offset okMsg
 je terminate
 inc al
terminate:
 int 21h
quit:
 mov ax,3
 int 10h
 mov ax,4c00h
 int 21h
end main
