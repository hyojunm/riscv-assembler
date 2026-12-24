# x0 as source and destination (writes to x0 are legal)
    add  x0, x1, x2
    addi x0, x0, 0
    add  x1, x0, x0
    sub  x2, x0, x3
    xori x4, x0, -1
