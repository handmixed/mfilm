; Header, then the way in: its variables, and module_main(drive). first5.c gave it a stack.
        .section .start,"ax"
        .long   0x4D464431, 0, 0
        .global _start
_start: ldi:32  #data_from,r1
        ldi:32  #data_at,r2
        ldi:32  #data_end,r3
2:      cmp     r3,r2
        bnc     3f
        ld      @r1,r5
        st      r5,@r2
        add     #4,r1
        add     #4,r2
        bra     2b
3:      ldi:32  #mod_end,r3
        ldi:8   #0,r5
4:      cmp     r3,r2
        bnc     5f
        st      r5,@r2
        add     #4,r2
        bra     4b
5:      ldi:32  #module_main,r12
        jmp     @r12
