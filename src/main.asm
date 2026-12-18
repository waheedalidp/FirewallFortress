; FIREWALL FORTRESS - COAL Lab CS 226L, Air University Karachi
; Group member 1: ____________________ Roll: __________
; Group member 2: ____________________ Roll: __________
; Group member 3: ____________________ Roll: __________
; Original offline tower-defense game; all runtime logic is 8086 assembly.
.8086
.MODEL SMALL
.STACK 200h
INCLUDE include/constants.inc
INCLUDE include/graphics_macros.inc
INCLUDE include/game_constants.inc
.DATA
    testFlag DB 0
    exitMsg DB 'Firewall Fortress closed.',13,10,24h
    passMsg DB 'FF_SMOKE_OK',13,10,'FF_GFX_OK',13,10,'FF_CORE_OK',13,10,'FF_ADV_OK',13,10,'FF_POLISH_OK',13,10,'FF_UX_OK',13,10,'FF_COMBAT_OK',13,10,'FF_VISUAL_OK',13,10,'FF_CAMPAIGN_OK',13,10,24h
    failMsg DB 'FF_SMOKE_FAIL STEP ','$'
    testText DB 'A',0
INCLUDE src/game_data.inc
INCLUDE assets/game_data.inc
INCLUDE assets/palette.inc
INCLUDE assets/font.inc
INCLUDE assets/sprites.inc
INCLUDE assets/visual.inc

; Dedicated uninitialized far segment; never part of the 64 KiB DGROUP.
.FARDATA? FrameBufferSeg
frameBuffer DB 64001 DUP (?)

.FARDATA? BackdropSeg
backdrop DB 64000 DUP (?)

.CODE
main PROC
    ; At EXE entry ES is PSP. Recognize /TEST, otherwise run interactive game.
    mov ax,@data
    mov ds,ax
    xor cx,cx
    mov cl,es:[80h]
    mov si,81h
scan_space:
    jcxz mode_start
    cmp BYTE PTR es:[si],' '
    jne scan_arg
    inc si
    dec cx
    jmp scan_space
scan_arg:
    cmp cx,5
    jb mode_start
    cmp BYTE PTR es:[si],'/'
    jne mode_start
    cmp BYTE PTR es:[si+1],'T'
    jne mode_start
    cmp BYTE PTR es:[si+2],'E'
    jne mode_start
    cmp BYTE PTR es:[si+3],'S'
    jne mode_start
    cmp BYTE PTR es:[si+4],'T'
    jne mode_start
    mov testFlag,1
mode_start:
    call gfxMode
    mov ah,0Fh
    int 10h
    cmp al,13h
    jne failed
    call gfxPaletteLoad
    cmp testFlag,1
    jne interactive
    call testGraphics
    jc failed
    call testCore
    jc failed
    call testAdvanced
    jc failed
    call testPolish
    jc failed
    call testUX
    jc failed
    call testCombat
    jc failed
    call testVisual
    jc failed
    call testCampaign
    jc failed
    jmp success_exit
interactive:
    call loadBest
    call loadLeaderboard
    mov state,STATE_MENU
    mov menuChoice,0
    call drawState
main_loop:
    call soundService
    call matchClockService
    call pollKey
    or ax,ax
    jz main_tick
    call handleKey
    cmp state,STATE_EXIT
    je success_exit
    call drawState
main_tick:
    cmp state,STATE_PLAY
    jne main_loop
    cmp preparing,1
    jne main_simulation
    call bannerService
    jc main_build_draw
    call buildVisualDue
    jnc main_loop
main_build_draw:
    call drawState
    jmp main_loop
main_simulation:
    call tickDue
    jnc main_visual
    call updateGame
    mov visualPhase,0
    call drawState
    jmp main_loop
main_visual:
    call visualDue
    jnc main_loop
    call drawState
    jmp main_loop
success_exit:
    call speakerStop
    mov ax,0003h
    int 10h
    mov ah,0Fh
    int 10h
    cmp al,03h
    jne failed
    mov dx,OFFSET exitMsg
    cmp testFlag,1
    jne print_exit
    mov dx,OFFSET passMsg
print_exit:
    mov ah,09h
    int 21h
    mov ax,4C00h
    int 21h
failed:
    call speakerStop
    mov ax,0003h
    int 10h
    mov dx,OFFSET failMsg
    mov ah,09h
    int 21h
    mov dx,OFFSET testStep
    mov ah,09h
    int 21h
    mov ax,4C01h
    int 21h
main ENDP

; /TEST only: export exact live frame buffer through DOS file services.
; CF signals any failed create, write or close.
saveFrame PROC NEAR
    xor cx,cx
    mov ah,3Ch
    int 21h
    jc save_error
    mov bx,ax
    push ds
    mov ax,0A000h
    mov ds,ax
    xor dx,dx
    mov cx,FRAME_BYTES
    mov ah,40h
    int 21h
    pop ds
    jc save_close_error
    cmp ax,FRAME_BYTES
    jne save_close_error
    mov ah,3Eh
    int 21h
    ret
save_close_error:
    mov ah,3Eh
    int 21h
save_error:
    stc
    ret
saveFrame ENDP
INCLUDE src/graphics.inc
INCLUDE src/graphics_tests.inc
INCLUDE src/map.inc
INCLUDE src/economy.inc
INCLUDE src/enemies.inc
INCLUDE src/defenses.inc
INCLUDE src/game_state.inc
INCLUDE src/input.inc
INCLUDE src/ui.inc
INCLUDE src/core_tests.inc
INCLUDE src/advanced_tests.inc
INCLUDE src/polish.inc
INCLUDE src/polish_tests.inc
INCLUDE src/ux_tests.inc
INCLUDE src/combat.inc
INCLUDE src/combat_tests.inc
INCLUDE src/visual.inc
INCLUDE src/visual_tests.inc
INCLUDE src/campaign.inc
INCLUDE src/leaderboard.inc
INCLUDE src/campaign_ui.inc
INCLUDE src/campaign_tests.inc
END main
