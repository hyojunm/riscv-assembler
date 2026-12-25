# noexec
# ABI names, x-names, mixed; sp/fp/zero as base
    lw  a0, 0(sp)
    sw  ra, 12(sp)
    lw  s0, -4(fp)
    sw  t1, 8(s0)
    lbu t2, 0(a1)
    sb  a2, 3(a3)
    lhu x10, 2(t0)
    sh  x11, 6(gp)
    lw  tp, 0(zero)
    sw  zero, 0(a0)
