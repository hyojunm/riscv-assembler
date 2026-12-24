# a short realistic sequence mixing both formats
    addi a0, zero, 10
    addi a1, zero, 20
    add  a2, a0, a1
    sub  a3, a1, a0
    slli a4, a2, 2
    srli a5, a4, 1
    and  a6, a2, a3
    or   a7, a2, a3
    xor  t0, a6, a7
    slt  t1, a0, a1
    sltu t2, a1, a0
    addi t3, t0, -5
    srai t4, t3, 1
