; Firewall Fortress - Phases 04-11 playable core.
; COAL Lab CS 226L. Group names/roll numbers to be supplied.
.8086
.MODEL SMALL
.STACK 200h
INCLUDE include/constants.inc
INCLUDE include/graphics_macros.inc
INCLUDE include/game_constants.inc
.DATA
    testFlag DB 0
    exitMsg DB 'Firewall Fortress closed.',13,10,'
    passMsg DB 'FF_SMOKE_OK',13,10,'FF_GFX_OK',13,10,'FF_CORE_OK',13,10,'$'
    failMsg DB 'FF_SMOKE_FAIL STEP ','$'
    testText DB 'A',0
INCLUDE src/game_data.inc
INCLUDE assets/game_data.inc
INCLUDE assets/palette.inc
INCLUDE assets/font.inc
INCLUDE assets/sprites.inc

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
    call testGraphics
    jc failed
    cmp testFlag,1
    jne interactive
    call testCore
    jc failed
    jmp success_exit
interactive:
    mov state,STATE_MENU
    mov menuChoice,0
    call drawState
main_loop:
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
    call tickDue
    jnc main_loop
    call updateGame
    call drawState
    jmp main_loop
success_exit:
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
END main

    passMsg DB 'FF_SMOKE_OK',13,10,'FF_GFX_OK',13,10,'FF_CORE_OK',13,10,'$'
    failMsg DB 'FF_SMOKE_FAIL STEP ','$'
    testText DB 'A',0
INCLUDE src/game_data.inc
INCLUDE assets/game_data.inc
INCLUDE assets/palette.inc
INCLUDE assets/font.inc
INCLUDE assets/sprites.inc

.CODE
main PROC
    ; At EXE entry ES is PSP. Recognize /TEST, otherwise preview waits.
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
    call testGraphics
    jc failed
    cmp testFlag,1
    jne interactive
    call testCore
    jc failed
    jmp success_exit
interactive:
    mov state,STATE_MENU
    mov menuChoice,0
    call drawState
main_loop:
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
    call tickDue
    jnc main_loop
    call updateGame
    call drawState
    jmp main_loop
success_exit:
    mov ax,0003h
    int 10h
    mov ah,0Fh
    int 10h
    cmp al,03h
    jne failed
    mov dx,OFFSET passMsg
    mov ah,09h
    int 21h
    mov ax,4C00h
    int 21h
failed:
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
END main
