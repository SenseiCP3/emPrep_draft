PUSH 0
PUSH 3

loop:
    SWAP
    PUSH 10
    ADD
    SWAP
    PUSH 1
    SUB
    DUP
    JZ done
    JMP loop

done:
    POP
    PRINT
    HALT