# noexec
# distinct bit patterns in imm[11:5] vs imm[4:0] catch swapped fields
    sw x1, 0x01f(x2)
    sw x1, 0x020(x2)
    sw x1, 0x7e0(x2)
    sw x1, 0x555(x2)
    sw x1, -0x556(x2)
    sw x1, 1(x2)
    sw x1, 32(x2)
