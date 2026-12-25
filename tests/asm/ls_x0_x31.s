# noexec
# register field extremes
    lw x0, 0(x31)
    lw x31, 0(x0)
    sw x31, 0(x31)
    sw x0, 0(x0)
    lb x31, -1(x31)
