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