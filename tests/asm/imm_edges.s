# 12-bit signed immediate limits, decimal and hex
    addi  x1, x0, -2048
    addi  x1, x0, 2047
    addi  x1, x0, 0
    addi  x1, x0, -1
    addi  x1, x0, 0x7ff
    addi  x1, x0, -0x800
    xori  x2, x3, -1
    andi  x4, x5, 0x7ff
    ori   x6, x7, -0x800
    slti  x8, x9, -2048
    sltiu x10, x11, 2047
    sltiu x12, x13, -1
