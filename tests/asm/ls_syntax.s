# comment on its own line
lw a0, (sp)
sw a0, (sp)
lw a0, -0(sp)
lw a0,8(sp)
sw   a0 ,   8 ( sp )
	lw	a0,	8(sp)

lw a0, 0x10(sp)   # trailing comment
sw a0, -0x10(sp)# no space before comment
