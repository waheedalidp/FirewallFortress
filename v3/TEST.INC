.data
capEye db 'EYE.RAW',0
capDetails db 'DETAIL.RAW',0
capLose db 'LOSS.RAW',0
capOpen db 'OPEN.RAW',0
capClean db 'CLEAN.RAW',0
capField db "FIELD.RAW",0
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
 call testPatch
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
 cmp playState,0
 jne tLoseStep
 mov playState,1
tLoseStep:
 call stepGame
 cmp playState,1
 jbe tLose
 cmp playState,4
 jne failTest
 call render
 mov dx,offset capLose
 call capture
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
 mov ax,'D'
 call keyInput
 cmp detailsOpen,1
 jne failTest
 call render
 mov dx,offset capDetails
 call capture
 mov ax,'D'
 call keyInput
 cmp detailsOpen,0
 jne failTest
 mov screenId,7
 call render
 mov dx,offset capScores
 call capture
 call matrix
 mov dx,offset okMsg
 jmp report
selfTest endp
; Exercise all maps via real deployment, wave launch, upgrades and combat.
.data
planA db 2,45,2,65,2,2,3,87,3,107,3,67,3,92,3,112,3,132,3,154
 db 3,94,3,114,3,134,3,152,3,151,3,150,3,149,3,148,3,147
 db 3,95,3,96,3,97,3,98,3,99,3,54,3,55,3,56,3,57,3,58
 db 3,59,3,88,3,89,3,90,3,91,3,68,3,69,3,70,3,71,0
planB db 4,64,4,144,4,153-20+1,4,149,4,72,0
.code
testBuy proc near
 lodsb
 or al,al
 jz tbFinish
 cmp al,available
 ja tbFinish
 mov choice,al
 lodsb
 mov cursor,al
 push si
 call deploy
 pop si
 jmp testBuy
tbFinish:
 ret
testBuy endp
testRun proc near
 call reset
trBuild:
 cmp available,4
 jb trBasic
 mov si,offset planB
 call testBuy
trBasic:
 mov si,offset planA
 call testBuy
 cmp available,5
 jb trStart
 xor si,si
trUpgrade:
 cmp si,towerCount
 jae trStart
 mov al,towerCell[si]
 mov cursor,al
 push si
 mov ax,'U'
 call keyInput
 pop si
 inc si
 jmp trUpgrade
trStart:
 mov ax,32
 call keyInput
 cmp playState,1
 jne trFail
trTick:
 cmp mapId,0
 jne trAdvance
 cmp enhanced,1
 jne trAdvance
 cmp survival,0
 jne trAdvance
 cmp wave,5
 jne trAdvance
 cmp ticks,174
 jne trAdvance
 call render
 mov dx,offset capField
 call capture
trAdvance:
 call stepGame
 cmp ticks,3000
 ja failTest
 cmp playState,1
 je trTick
 cmp playState,0
 jne trFinish
 cmp survival,0
 je trBuild
 cmp wave,6
 jb trBuild
 cmp killTable[8],1
 jne failTest
 ret
trFinish:
 cmp playState,3
 jne trFail
 cmp wavesWon,5
 jne trFail
 cmp enhanced,0
 je trOK
 cmp killTable[8],1
 jne trFail
trOK:
 ret
trFail:
 mov al,byte ptr wave
 add al,48
 mov testStep[1],al
 jmp failTest
testRun endp
matrix proc near
 mov screenId,0
 mov mapId,0
 mov difficulty,1
matrixLoop:
 call initVideo
 jc failTest
 mov enhanced,0
 mov al,mapId
 add al,'A'
 mov testStep,al
 call testRun
 mov enhanced,1
 mov al,mapId
 add al,'E'
 mov testStep,al
 call testRun
 inc mapId
 cmp mapId,4
 jb matrixLoop
 mov mapId,0
 mov survival,1
 mov testStep,'S'
 call testRun
 mov survival,0
 mov testStep,'T'
 mov difficulty,2
 call reset
 cmp credits,200
 jne failTest
 mov wave,5
 call newWave
 mov remaining,1
 call spawner
 cmp life[0],1200
 jne failTest
 mov difficulty,0
 call reset
 cmp credits,400
 jne failTest
 mov wave,5
 call newWave
 mov remaining,1
 call spawner
 cmp life[0],450
 jne failTest
 mov testStep,'U'
 mov difficulty,1
 call reset
 call deploy
 mov ax,'Z'
 call keyInput
 cmp credits,300
 jne failTest
 call deploy
 mov wave,4
 call newWave
 mov ax,'U'
 call keyInput
 cmp levels[0],1
 jne failTest
 mov playState,1
 mov ax,'R'
 call keyInput
 mov ax,'Y'
 call keyInput
 cmp credits,247
 jne failTest
 cmp towerCount,0
 jne failTest
 ret
matrix endp

; Use the normal hit loop against a lone hidden target in range.
eyeFixture proc near
 call reset
 mov wave,3
 call newWave
 mov banner,0
 mov spawned,2
 mov kinds[0],4
 mov life[0],26
 mov maxLife[0],26
 mov travel[0],130
 mov towerCount,1
 mov towerCell[0],45
 mov towerType[0],2
 mov waitSpawn,90
 mov playState,1
 ret
eyeFixture endp
testPatch proc near
 mov testStep,'V'
 call eyeFixture
 call stepGame
 cmp life[0],26
 jne failTest
 mov towerType[0],3
 mov life[0],4
 call stepGame
 cmp life[0],0
 jne failTest
 cmp killTable[6],1
 jne failTest
 call eyeFixture
 mov towerType[0],4
 call stepGame
 cmp reveal[0],1
 jne failTest
 mov towerType[0],2
 mov delayLeft[0],0
 call stepGame
 cmp life[0],15
 jne failTest
 call render
 mov dx,offset capEye
 call capture
 call reset
 mov elapsed,538
 call render
 mov elapsed,61
 mov wave,2
 call newWave
 call render
 mov dx,offset capOpen
 call capture
 call reset
 mov elapsed,61
 mov wave,2
 call newWave
 call render
 mov dx,offset capClean
 call capture
 ret
testPatch endp
