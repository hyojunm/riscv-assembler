# noexec
# 12-bit signed offset limits; stores split imm into [11:5] and [4:0]
    lw x1, -2048(x2)
    lw x1, 2047(x2)
    lw x1, -1(x2)
    lw x1, 0(x2)
    sw x1, -2048(x2)
    sw x1, 2047(x2)
    sw x1, -1(x2)
    sw x1, 0(x2)
    sb x3, -2048(x4)
    sh x3, 2047(x4)
    lb x5, -1(x6)
    lhu x5, 2047(x6)
