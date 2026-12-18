silence proc near
 in al,61h
 and al,0fch
 out 61h,al
 mov soundLive,0
 ret
silence endp
beep proc near
 cmp testing,1
 je beepDone
 cmp soundOn,0
 je beepDone
 push ax
 mov al,0b6h
 out 43h,al
 mov ax,1450
 out 42h,al
 mov al,ah
 out 42h,al
 in al,61h
 or al,3
 out 61h,al
 mov soundLive,1
 mov ax,uiTick
 mov audioTick,ax
 pop ax
beepDone:
 ret
beep endp

; Clock uses tenths of a BIOS tick. Planning counts, pause does not.
timeService proc near
 xor ah,ah
 int 1ah
 mov ax,dx
 sub ax,scanTick
 mov scanTick,dx
 mov uiTick,dx
 cmp soundLive,0
 je tsClock
 cmp dx,audioTick
 je tsClock
 push ax
 call silence
 pop ax
tsClock:
 cmp screenId,0
 jne tsDone
 cmp playState,2
 jae tsDone
 cmp ax,200
 ja tsDone
 mov bx,10
 mul bx
 add timePart,ax
tsSecond:
 cmp timePart,182
 jb tsCombat
 sub timePart,182
 cmp elapsed,5999
 jae tsCombat
 inc elapsed
 jmp tsSecond
tsCombat:
 cmp playState,1
 jne tsDone
 add battlePart,ax
tsNext:
 cmp battlePart,182
 jb tsDone
 sub battlePart,182
 cmp battleTime,5999
 jae tsDone
 inc battleTime
 jmp tsNext
tsDone:
 ret
timeService endp
ageVisual proc near
 cmp detectedTicks,0
 je avBanner
 dec detectedTicks
avBanner:
 cmp banner,0
 je avRefund
 dec banner
avRefund:
 cmp refundLife,0
 je avNotice
 dec refundLife
avNotice:
 cmp banner,0
 jne avEnemies
 cmp notice,0
 je avEnemies
 dec notice
 jnz avEnemies
 mov achievement,0
avEnemies:
 xor si,si
avOne:
 cmp si,spawned
 jae avBuild
 cmp hitFx[si],0
 je avNext
 dec hitFx[si]
avNext:
 add si,2
 jmp avOne
avBuild:
 xor di,di
avSlot:
 cmp di,towerCount
 jae avEnd
 cmp buildFx[di],0
 je avAnother
 dec buildFx[di]
avAnother:
 inc di
 jmp avSlot
avEnd:
 ret
ageVisual endp
main proc
 cld
 mov ax,@data
 mov ds,ax
 cmp byte ptr es:[80h],0
 je boot
 mov testing,1
 mov savePath,offset scratchFile
boot:
 call initVideo
 jc fatal
 cmp testing,1
 je selfTest
 call loadData
 call render
 call timeService
poll:
 call timeService
 mov ah,1
 int 16h
 jz timing
 xor ah,ah
 int 16h
 mov scanCode,ah
 call keyInput
 call render
timing:
 cmp screenId,1
 jne timeGame
 mov ax,uiTick
 sub ax,menuClock
 cmp ax,5
 jb poll
 mov ax,uiTick
 mov menuClock,ax
 call menuPulse
 call present
 jmp poll
timeGame:
 cmp screenId,0
 jne poll
 cmp playState,2
 je rebase
 cmp playState,4
 je rebase
 mov dx,uiTick
 sub dx,lastClock
 cmp dx,2
 jb poll
 mov ax,uiTick
 mov lastClock,ax
 cmp playState,3
 je repaint
 call ageVisual
 cmp dialog,0
 jne repaint
 call stepGame
repaint:
 call render
 jmp poll
rebase:
 mov ax,uiTick
 mov lastClock,ax
 jmp poll
main endp
