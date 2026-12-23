.main:

move r1,0
move r2,0
.while_block1:

less rg3, r1, 5
jne .while_end1

move r2, 0
.while_block2:

less rg4, r2, 4
jne .while_end2

more rg5, r2, 2
jne .else_block3

add rg6, r1, r2
move rax, rg6
ret
.else_block3:

add rg7, r2, 1
move r2, rg7
.end_if3:

jmp .while_block2

.while_end2:

add rg8, r1, 1
move r1, rg8
jmp .while_block1

.while_end1:

move rax, 100
ret
