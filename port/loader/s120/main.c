#include "../generic/check_compat.c"

extern long *blob_chdk_core;
extern long blob_chdk_core_size;

#define LED_PR 0xd20b0994 // S120 green status LED (verified on hardware)

void __attribute__((noreturn)) my_restart()
{
    check_compat();

    long *dst = (long*)MEMISOSTART;
    const long *src = blob_chdk_core;
    long length = (blob_chdk_core_size + 3) >> 2;

    core_copy(src, dst, length);

    // allow boot on short press (verified @ 0xfc0d5c6c for s120 1.01a)
    *(volatile unsigned *)(0x4ffc) = 0x12345678;

    asm volatile (
    "mov     r1, %1\n"
    "mov     r0, %0\n"
            "    cmp.w   r1, #0x4000\n"
            "    bhs     L2\n"
            "    dsb     sy\n"
            "    add     r1, r0\n"
            "    bic     r0, r0, #0x1f\n"
            "L1:\n"
            "    mcr     p15, #0, r0, c7, c10, #1\n"
            "    add.w   r0, r0, #0x20\n"
            "    cmp     r0, r1\n"
            "    blo     L1\n"
            "    dsb     sy\n"
            "    b L5\n"
            "L2:\n"
            "    dsb     sy\n"
            "    mov.w   r1, #0\n"
            "L3:\n"
            "    mov.w   r0, #0\n"
            "L4:\n"
            "    orr.w   r2, r1, r0\n"
            "    mcr     p15, #0, r2, c7, c10, #2\n"
            "    add.w   r0, r0, #0x20\n"
            "    cmp     r0, #0x1000\n"
            "    bne     L4\n"
            "    add.w   r1, r1, #0x40000000\n"
            "    cmp     r1, #0\n"
            "    bne     L3\n"
            "    dsb     sy\n"
            "L5:\n"

    // start execution at MEMISOSTART in thumb mode
    "mov     r0, %0\n"
    "add     r0, r0, #1\n"
    "bx      r0\n"
    : : "r"(MEMISOSTART), "r"(((blob_chdk_core_size+3)>>2)<<2) : "memory","r0","r1","r2","r3","r4"
    );
    while(1);
}
