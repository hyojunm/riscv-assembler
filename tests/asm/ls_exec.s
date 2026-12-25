    addi x5, x0, 1
    slli x5, x5, 31          # x5 = 0x80000000
    addi x5, x5, 1024        # x5 = 0x80000400 (past the code, inside mapped RAM)
    addi x6, x0, -1
    sb   x6, 0(x5)           # byte 0xff
    lb   x7, 0(x5)           # -1  (sign-extended)
    lbu  x8, 0(x5)           # 255 (zero-extended)
    addi x9, x0, 0x7ff
    sh   x9, 4(x5)
    lh   x10, 4(x5)          # 0x7ff
    lhu  x11, 4(x5)          # 0x7ff
    addi x12, x0, -2
    sh   x12, 8(x5)
    lh   x13, 8(x5)          # -2
    lhu  x14, 8(x5)          # 0xfffe
    addi x15, x0, 1234
    sw   x15, 12(x5)
    lw   x16, 12(x5)         # 1234
    addi x17, x5, 16
    sw   x15, -4(x17)        # same address as 12(x5)
    lw   x18, 12(x5)         # 1234
    sw   x6, 16(x5)
    lb   x19, 17(x5)         # 0xff byte in the middle of a word
    lw   x20, 16(x5)         # 0xffffffff
