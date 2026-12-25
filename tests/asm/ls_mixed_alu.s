# noexec
# loads/stores between ALU instructions (shared lexer/table paths)
    addi sp, sp, -16
    sw   ra, 12(sp)
    sw   s0, 8(sp)
    addi s0, sp, 16
    lw   a0, -4(s0)
    add  a1, a0, a0
    sw   a1, -8(s0)
    lw   s0, 8(sp)
    lw   ra, 12(sp)
    addi sp, sp, 16
