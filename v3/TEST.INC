.data
capMain db 'MENU.RAW',0
capGame db 'GAME.RAW',0
capResult db 'RESULTS.RAW',0
capScores db 'RANKS.RAW',0
capBoss db 'BOSS.RAW',0
testName db 'WAHEED ALI 12345',0
.code
selfTest proc near
 call render
 mov dx,offset capMain
 call capture
 mov testStep,'1'
 mov ax,13
 call keyInput
 mov si,offset testName
tName:
 lodsb
 or al,al
 jz tBegin
 push si
 call keyInput
 pop si
 jmp tName
tBegin:
 cmp nameLen,16
 jne failTest
 mov ax,13
 call keyInput
 cmp credits,300
 jne failTest
 mov ax,13
 call keyInput
 cmp credits,200
 jne failTest
 mov ax,'G'
 call keyInput
 mov cursor,44
 mov ax,13
 call keyInput
 cmp towerCell,44
 jne failTest
 mov ax,'R'
 call keyInput
 mov ax,'Y'
 call keyInput
 cmp credits,300
 jne failTest
 mov testStep,'2'
 call reset
 mov banner,0
 call deploy
 mov cursor,3
 mov choice,1
 call deploy
 mov cursor,47
 mov choice,2
 call deploy
 mov playState,1
 mov cx,27
tSim:
 push cx
 call stepGame
 pop cx
 loop tSim
 call render
 mov dx,offset capGame
 call capture
 mov testStep,'3'
 call reset
 mov wave,5
 call newWave
 mov remaining,1
 mov banner,0
 mov playState,1
 call stepGame
 cmp life[0],750
 jne failTest
 mov life[0],500
 call stepGame
 cmp bossStage,2
 jne failTest
 mov life[0],340
 call stepGame
 cmp bossStage,3
 jne failTest
 mov life[0],150
 call stepGame
 cmp bossStage,4
 jne failTest
 call render
 mov dx,offset capBoss
 call capture
 mov testStep,'4'
 call reset
 mov playState,1
tLose:
 call stepGame
 cmp playState,1
 je tLose
 cmp playState,4
 jne failTest
 mov testStep,'5'
 call reset
 mov score,23000
 mov playState,3
 mov wavesWon,5
 mov elapsed,225
 call finishRun
 cmp placeNum,1
 jne failTest
 cmp grade,'S'
 jne failTest
 mov unlocked,0
 call loadData
 cmp unlocked,1
 jne failTest
 call render
 mov dx,offset capResult
 call capture
 mov screenId,7
 call render
 mov dx,offset capScores
 call capture
 mov dx,offset okMsg
 jmp report
selfTest endp
