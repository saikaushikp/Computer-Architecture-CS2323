addi x1, x0, 42
addi x2, x0, -10
lui x3, 0xde
addi x3, x3, -273
lui x20, 0x10
sb x1, 0(x20)
sh x2, 4(x20)
sw x3, 8(x20)
sd x3, 16(x20)
lb x4, 0(x20)
lbu x5, 0(x20)
lh x6, 4(x20)
lhu x7, 4(x20)
lw x8, 8(x20)
lwu x9, 8(x20)
ld x10, 16(x20)
addi x11, x20, 100
sw x1, 12(x11)
lw x12, 12(x11)
add x0, x0, x0