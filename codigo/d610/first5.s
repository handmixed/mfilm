        .section .start,"ax"
        .long 0x4D464431, 0, 0
        ldi:32 #first,r12
        jmp @r12
        .align 2
        .global run
; int run(entry, drive, stack): on its own stack, and back
run:    st      rp,@-r15
        st      r8,@-r15
        mov     r15,r8
        mov     r6,r15
        mov     r4,r12
        mov     r5,r4
        call    @r12
        mov     r8,r15
        ld      @r15+,r8
        ld      @r15+,rp
        ret
        .p2align 2
        .global loop_at, loop_end
; r4 turns of what a program mostly does: straight code and a branch
        .balign 4
loop_at: ldi:8  #0,r0
1:      add     #1,r0
        add     #1,r0
        add     #1,r0
        add     #1,r0
        add     #1,r0
        add     #1,r0
        add2    #-1,r4
        bne     1b
        ret
        nop
loop_end:
        .align 2
