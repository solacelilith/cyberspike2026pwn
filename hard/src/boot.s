.global _start
.section .text

_start:
    ldr sp, =stack_top
    bl kmain

    /* PSCI SYSTEM_OFF */
    ldr r0, =0x84000008
    hvc #0
