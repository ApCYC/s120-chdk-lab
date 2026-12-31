.section .entry
.code 16
.align 2
.syntax unified
    LDR     SP, =0x8000
    B       my_restart
