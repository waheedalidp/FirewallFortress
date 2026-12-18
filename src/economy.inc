; Saturating word arithmetic. AX amount, preserved.
addCredits PROC NEAR
    add creditsEarned,ax
    jnc ac_total_ok
    mov creditsEarned,0FFFFh
ac_total_ok:
    add credits,ax
    jnc ac_done
    mov credits,0FFFFh
ac_done:
    ret
addCredits ENDP

addScore PROC NEAR
    add score,ax
    jnc as_done
    mov score,0FFFFh
as_done:
    ret
addScore ENDP

; AX damage. Clamp before subtract, never unsigned wrap.
damageServer PROC NEAR
    mov comboCount,0
    cmp ax,serverHP
    jb ds_sub
    mov serverHP,0
    ret
ds_sub:
    sub serverHP,ax
    ret
damageServer ENDP
