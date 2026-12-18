; BIOS input, modal dialogs, menu and placement.
findTower proc near
 xor di,di
ftLoop:
 cmp di,towerCount
 jae ftNo
 mov al,towerCell[di]
 cmp al,cursor
 je ftFound
 inc di
 jmp ftLoop
ftNo:
 stc
 ret
ftFound:
 clc
 ret
findTower endp

copySlot macro field
 mov al,field[si]
 mov field[di],al
endm
quoteSale proc near
 xor bx,bx
 mov bl,towerType[di]
 dec bx
 shl bx,1
 mov ax,cost[bx]
 cmp levels[di],0
 je qsBase
 add ax,75
qsBase:
 cmp playState,1
 jne qsDone
 mov bx,7
 mul bx
 mov bx,10
 div bx
qsDone:
 mov refund,ax
 ret
quoteSale endp
sellTower proc near
 call quoteSale
 add credits,ax
 jnc slNormal
 mov credits,65535
slNormal:
 mov refundLife,15
 dec towerCount
 mov si,towerCount
 copySlot towerCell
 copySlot towerType
 copySlot gateCell
 copySlot levels
 copySlot delayLeft
 copySlot flash
 copySlot aimAt
 copySlot towerKills
 copySlot disabled
 copySlot buildFx
 mov dialog,0
 mov undoSlot,255
 mov moving,255
 mov inspect,0
 call beep
 ret
sellTower endp
goMenu proc near
 call silence
 mov screenId,1
 mov menuIndex,0
 mov returnScore,0
 ret
goMenu endp
startRun proc near
 call initVideo
 jc fatal
 mov screenId,0
 call reset
 ret
startRun endp
keyInput proc near
 mov keyScan,ah
 cmp al,'a'
 jb kUpper
 cmp al,'z'
 ja kUpper
 sub al,32
kUpper:
 cmp screenId,11
 je nameKey
 cmp al,27
 jne kRoute
 cmp screenId,1
 je quit
 cmp screenId,7
 jne kEscape
 cmp returnScore,1
 jne kEscape
 mov returnScore,0
 mov screenId,0
 ret
kEscape:
 jmp goMenu
kRoute:
 cmp screenId,0
 je kGame
 cmp screenId,1
 je menuKey
 cmp screenId,3
 je mapKey
 cmp screenId,5
 je encKey
 cmp al,13
 je goMenu
 cmp screenId,9
 jne kConfig
 cmp al,'K'
 jne kSound
 xor shakeOn,1
 ret
kSound:
 cmp al,'M'
 jne kDone
 xor soundOn,1
 call silence
 ret
kConfig:
 cmp screenId,7
 jne kConfigOnly
 cmp returnScore,1
 je kDone
 cmp al,'V'
 jne kRankMap
 xor survival,1
 ret
kRankMap:
 cmp al,'T'
 jne kConfigOnly
 inc mapId
 mov al,mapId
 cmp al,unlocked
 jbe kDone
 mov mapId,0
 ret
kConfigOnly:
 cmp screenId,7
 je kMode
 cmp screenId,4
 jne kDone
kMode:
 cmp al,'E'
 jne kDiff
 xor enhanced,1
 ret
kDiff:
 cmp al,'D'
 jne kDone
 inc difficulty
 cmp difficulty,3
 jb kDone
 mov difficulty,0
 ret
kGame:
 cmp playState,3
 jb kLive
 cmp al,13
 je startRun
 cmp al,'D'
 jne keyResultExit
 xor detailsOpen,1
 ret
keyResultExit:
 cmp al,'X'
 je quit
 cmp al,'S'
 jne kDone
 mov returnScore,1
 mov screenId,7
 ret
kLive:
 cmp dialog,0
 je kPause
 cmp al,'N'
 jne kYes
 mov dialog,0
 ret
kYes:
 cmp al,'Y'
 jne kDone
 call findTower
 jnc sellTower
 ret
kPause:
 cmp al,'M'
 je kSound
 cmp al,'P'
 jne kNormal
 cmp playState,2
 je kResume
 mov al,playState
 mov prePause,al
 mov playState,2
 call silence
 ret
kResume:
 mov al,prePause
 mov playState,al
 ret
kNormal:
 cmp playState,2
 je kDone
 mov banner,0
 mov status,0
 mov refundLife,0
 cmp al,'I'
 jne kNotInfo
 xor inspect,1
 ret
kNotInfo:
 mov inspect,0
 cmp al,13
 je deploy
 cmp al,'G'
 jne kMoving
 cmp playState,0
 jne kDone
 cmp moving,255
 je kGrab
 mov moving,255
 ret
kGrab:
 call findTower
 jc kNone
 mov ax,di
 mov moving,al
 mov al,towerType[di]
 mov choice,al
 ret
kMoving:
 cmp moving,255
 jne kMove
 cmp al,' '
 jne kAction
 cmp playState,0
 jne kDone
 mov playState,1
 mov undoSlot,255
 call beep
 ret
kAction:
 cmp al,'R'
 jne kUndo
 call findTower
 jc kNone
 call quoteSale
 mov dialog,1
 ret
kUndo:
 cmp al,'Z'
 jne kUpgrade
 cmp playState,0
 jne kDone
 cmp undoSlot,255
 je kDone
 xor ax,ax
 mov al,undoSlot
 mov di,ax
 jmp sellTower
kUpgrade:
 cmp al,'U'
 jne kPick
 call findTower
 jc kNone
 mov status,4
 cmp enhanced,1
 jne kDone
 cmp wave,4
 jb kDone
 cmp levels[di],0
 jne kDone
 mov status,2
 cmp credits,75
 jb kDone
 sub credits,75
 add spent,75
 inc upgrades
 mov levels[di],1
 mov status,0
 call beep
 ret
kPick:
 cmp al,'1'
 jb kMove
 cmp al,'5'
 ja kMove
 sub al,'0'
 cmp al,available
 jbe kAllowed
 mov status,3
 ret
kAllowed:
 mov choice,al
 ret
kNone:
 mov status,5
 ret
kMove:
 cmp al,'A'
 jne kRight
 mov scanCode,4bh
kRight:
 cmp al,'D'
 jne kUp
 mov scanCode,4dh
kUp:
 cmp al,'W'
 jne kDown
 mov scanCode,48h
kDown:
 cmp al,'S'
 jne kArrow
 mov scanCode,50h
kArrow:
 jmp keyArrows
kDone:
 ret
keyInput endp

menuKey proc near
 cmp ah,48h
 je mnUp
 cmp al,'W'
 je mnUp
 cmp ah,50h
 je mnDown
 cmp al,'S'
 je mnDown
 cmp al,13
 jne mnEnd
 mov al,menuIndex
 cmp al,9
 je quit
 cmp al,1
 jbe mnPlay
 inc al
 mov screenId,al
 mov encyIdx,0
 mov returnScore,0
 ret
mnPlay:
 cmp al,1
 jne mnName
 cmp unlocked,3
 jb mnEnd
 cmp campaignClear,1
 jne mnEnd
mnName:
 mov survival,al
 mov screenId,11
 mov nameLen,0
 mov player,0
 ret
mnUp:
 cmp menuIndex,0
 jne mnDec
 mov menuIndex,10
mnDec:
 dec menuIndex
 ret
mnDown:
 inc menuIndex
 cmp menuIndex,10
 jb mnEnd
 mov menuIndex,0
mnEnd:
 ret
menuKey endp
mapKey proc near
 cmp al,13
 je goMenu
 cmp ah,4bh
 je mapPrev
 cmp ah,48h
 je mapPrev
 cmp ah,4dh
 je mapNext
 cmp ah,50h
 jne mapRet
mapNext:
 mov al,mapId
 cmp al,unlocked
 jae mapRet
 inc mapId
 ret
mapPrev:
 cmp mapId,0
 je mapRet
 dec mapId
mapRet:
 ret
mapKey endp
encKey proc near
 cmp al,13
 je goMenu
 cmp ah,4bh
 jne encRight
 cmp encyIdx,0
 jne encDec
 mov encyIdx,13
encDec:
 dec encyIdx
 ret
encRight:
 cmp ah,4dh
 jne encEnd
 inc encyIdx
 cmp encyIdx,13
 jb encEnd
 mov encyIdx,0
encEnd:
 ret
encKey endp
nameKey proc near
 cmp al,27
 je goMenu
 cmp al,13
 je nkLaunch
 xor bx,bx
 mov bl,nameLen
 cmp al,8
 jne nkAdd
 or bx,bx
 jz nkEnd
 dec nameLen
 mov player[bx-1],0
 ret
nkAdd:
 cmp bl,16
 jae nkEnd
 cmp al,' '
 jne nkDigit
 or bx,bx
 jz nkEnd
 jmp nkStore
nkDigit:
 cmp al,'0'
 jb nkEnd
 cmp al,'9'
 jbe nkStore
 cmp al,'A'
 jb nkEnd
 cmp al,'Z'
 ja nkEnd
nkStore:
 mov player[bx],al
 mov player[bx+1],0
 inc nameLen
nkEnd:
 ret
nkLaunch:
 cmp nameLen,0
 jne startRun
 mov player,'P'
 mov player[1],'1'
 mov player[2],0
 jmp startRun
nameKey endp
