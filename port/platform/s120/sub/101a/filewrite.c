#include "lolevel.h"
#include "platform.h"

typedef struct {
    unsigned int address;
    unsigned int length;
} cam_ptp_data_chunk; // camera specific structure

#define MAX_CHUNKS_FOR_FWT 7 // filewritetask jump table entries 0-6

/*
 * fwt_data_struct: verified against S120 1.01a task_FileWrite (0xfc068b6f),
 * sub_fc068974 (open), sub_fc068dd6 (write), and sub_fc068a78 (close).
 */
typedef struct
{
    int unkn1;                // 0x00 message number
    int file_offset;          // 0x04
    int maybe_full_size;      // 0x08
    int unkn2, unkn3;         // 0x0c, 0x10
    cam_ptp_data_chunk pdc[MAX_CHUNKS_FOR_FWT]; // 0x14 - 0x4b (verified @ 0xfc068de4)
    int maybe_seek_flag;      // 0x4c (verified @ 0xfc068978, 0xfc068a7c)
    int unkn5, unkn6;         // 0x50, 0x54
    char name[32];            // 0x58 (verified @ 0xfc06898a, 0xfc068aaa)
} fwt_data_struct;

#include "../../../generic/filewrite.c"

/*************************************************************/
// S120 1.01a task_FileWrite @ 0xfc068b6f
void __attribute__((naked,noinline)) filewritetask() {
    asm volatile (
"    push    {r2, r3, r4, r5, r6, lr}\n"
"    ldr     r5, =0x00022458\n"
"loc_fc068b72:\n"
"    movs    r2, #0\n"
"    add     r1, sp, #4\n"
"    ldr     r0, [r5, #0x10]\n"
"    blx     sub_fc2b2908\n" // j_ReceiveMessageQueue
"    cbz     r0, loc_fc068b8a\n"
"    movs    r0, #0\n"
"    movw    r2, #0x3f5\n"
"    ldr     r1, =0xfc068d04\n" // *"dwFWrite.c"
"    blx     sub_fc2b2a88\n" // j_DebugAssert
"loc_fc068b8a:\n"
"    ldr     r0, [sp, #4]\n"
"    ldr     r1, [r0]\n"
"    cmp     r1, #0xd\n"
"    bhs     loc_fc068b72\n"
"    tbb     [pc, r1]\n" // (jumptable r1 13 elements)
"branchtable_fc068b96:\n"
"    .byte((loc_fc068c30 - branchtable_fc068b96) / 2)\n" // (case 0)
"    .byte((loc_fc068c30 - branchtable_fc068b96) / 2)\n" // (case 1)
"    .byte((loc_fc068c30 - branchtable_fc068b96) / 2)\n" // (case 2)
"    .byte((loc_fc068c30 - branchtable_fc068b96) / 2)\n" // (case 3)
"    .byte((loc_fc068c30 - branchtable_fc068b96) / 2)\n" // (case 4)
"    .byte((loc_fc068c30 - branchtable_fc068b96) / 2)\n" // (case 5)
"    .byte((loc_fc068c30 - branchtable_fc068b96) / 2)\n" // (case 6)
"    .byte((loc_fc068c36 - branchtable_fc068b96) / 2)\n" // (case 7)
"    .byte((loc_fc068ba4 - branchtable_fc068b96) / 2)\n" // (case 8)
"    .byte((loc_fc068bce - branchtable_fc068b96) / 2)\n" // (case 9)
"    .byte((loc_fc068bee - branchtable_fc068b96) / 2)\n" // (case 10)
"    .byte((loc_fc068baa - branchtable_fc068b96) / 2)\n" // (case 11)
"    .byte((loc_fc068bc8 - branchtable_fc068b96) / 2)\n" // (case 12)
".align 1\n"
"loc_fc068ba4:\n"   // case 8 - close
"    bl      sub_fc068d92\n"
"    b       loc_fc068b72\n"

"loc_fc068baa:\n"   // case 11 - create dir
"    mov     r4, r0\n"
"    adds    r0, #0x58\n"
"    mov     r6, r0\n"
"    bl      sub_fc31a9c2\n"
"    movs    r1, #0\n"
"    bl      sub_fc071376\n"
"    ldr     r0, [r4, #0xc]\n"
"    bl      sub_fc0cb17e\n"
"    mov     r0, r6\n"
"    bl      sub_fc31b07a\n" // PrepareDirectory_0
"    b       loc_fc068c18\n"

"loc_fc068bc8:\n"   // case 12 - open (main hook)
"    bl      sub_fc068974_my\n"
"    b       loc_fc068b72\n"

"loc_fc068bce:\n"   // case 9 - seek
"    ldr     r1, [r0, #4]\n"
"    movs    r2, #0\n"
"    mov     r4, r0\n"
"    ldr     r0, [r5, #4]\n"
"    bl      _lseek\n"
"    adds    r0, r0, #1\n"
"    bne     loc_fc068b72\n"
"    ldr     r0, =0x09200001\n"
"    mov     r1, r4\n"
"    adds    r0, #0x12\n"
"    str     r0, [r4, #0x10]\n"
"    movs    r0, #7\n"
"    bl      sub_fc068900\n"
"    b       loc_fc068b72\n"

"loc_fc068bee:\n"   // case 10 - cache flush
"    mov     r4, r0\n"
"    ldrsb.w r0, [r0, #0x58]\n"
"    cmp     r0, #0\n"
"    beq     loc_fc068b72\n"
"    strb.w  r0, [sp]\n"
"    movs    r0, #0\n"
"    strb.w  r0, [sp, #1]\n"
"    add.w   r0, r4, #0x58\n"
"    mov     r6, r0\n"
"    bl      sub_fc31a9c2\n"
"    movs    r1, #0\n"
"    bl      sub_fc071376\n"
"    mov     r0, sp\n"
"    bl      sub_fc0cb18a\n"
"loc_fc068c18:\n"
"    mov     r0, r6\n"
"    bl      sub_fc31a9c2\n"
"    ldr     r1, [r5, #0x1c]\n"
"    bl      sub_fc0713d4\n"
"    ldr     r1, [r5, #0x14]\n"
"    cmp     r1, #0\n"
"    beq     loc_fc068b72\n"
"    ldr     r0, [r4, #0x10]\n"
"    blx     r1\n"
"    b       loc_fc068b72\n"

"loc_fc068c30:\n"   // case 0-6 - write stage
"    bl      sub_fc068dd6_my\n"
"    b       loc_fc068b72\n"

"loc_fc068c36:\n"   // case 7 - close stage
"    bl      sub_fc068a78_my\n"
"    b       loc_fc068b72\n"
".ltorg\n"
    );
}

// message 12 - open
// S120 1.01a 0xfc068975
void __attribute__((naked,noinline)) sub_fc068974_my() {
    asm volatile (
"    push.w  {r4, r5, r6, r7, r8, sb, lr}\n"
"    mov     r4, r0\n"
"    bl      filewrite_main_hook\n" // + CHDK filewrite hook
"    mov     r0, r4\n"
"    ldr     r0, [r0, #0x4c]\n"
"    sub     sp, #0x3c\n"
"    lsls    r0, r0, #0x1f\n"
"    beq     loc_fc068a54\n"
"    ldr     r7, =0x00022458\n"
"    ldr     r0, [r7, #0x18]\n"
"    cbz     r0, loc_fc06898a\n"
"    blx     r0\n"
"loc_fc06898a:\n"
"    add.w   r0, r4, #0x58\n"
"    mov     r8, r0\n"
"    bl      sub_fc31a9c2\n"
"    movs    r1, #0\n"
"    bl      sub_fc071376\n"
"    ldr     r0, [r4, #0xc]\n"
"    bl      sub_fc0cb17e\n"
"    ldr     r0, [r4, #0x4c]\n"
"    movw    r5, #0x301\n"
"    lsls    r1, r0, #0x1b\n"
"    bpl     loc_fc0689ae\n"
"    movs    r5, #9\n"
"    b       loc_fc0689b4\n"
"loc_fc0689ae:\n"
"    lsls    r1, r0, #0x19\n"
"    bpl     loc_fc0689b4\n"
"    movs    r5, #1\n"
"loc_fc0689b4:\n"
"    lsls    r0, r0, #0x1a\n"
"    bmi     loc_fc0689be\n"
"    ldr     r0, [r4, #0x54]\n"
"    cmp     r0, #1\n"
"    bne     loc_fc0689c2\n"
"loc_fc0689be:\n"
"    orr     r5, r5, #0x8000\n"
"loc_fc0689c2:\n"
"    movw    sb, #0x1b6\n"
"    ldr     r6, [r4, #0xc]\n"
"    mov     r2, sb\n"
"    mov     r1, r5\n"
"    mov     r0, r8\n"
"    bl      fwt_open\n" // + replaces sub_fc31acd6 (j_Open_FW)
"    adds    r1, r0, #1\n"
"    bne     loc_fc068a10\n"
"    mov     r0, r8\n"
"    bl      sub_fc31b07a\n" // PrepareDirectory_0
"    movs    r2, #0xf\n"
"    mov     r1, r8\n"
"    add     r0, sp, #4\n"
"    blx     sub_fc2b2a40\n" // -> dry_memcpy_bytes
"    movs    r0, #0\n"
"    strb.w  r0, [sp, #0x13]\n"
"    movw    r1, #0x41ff\n"
"    str     r1, [sp, #0x24]\n"
"    strd    r0, r6, [sp, #0x2c]\n"
"    movs    r1, #0x10\n"
"    str     r6, [sp, #0x34]\n"
"    add     r0, sp, #4\n"
"    str     r6, [sp, #0x38]\n"
"    str     r1, [sp, #0x28]\n"
"    add     r1, sp, #0x24\n"
"    bl      sub_fc0fc862\n"
"    mov     r2, sb\n"
"    mov     r1, r5\n"
"    mov     r0, r8\n"
"    bl      _Open\n" // replaces sub_fc31acd6 (j_Open_FW)
"loc_fc068a10:\n"
"    mov     r5, r0\n"
"    str     r0, [r7, #4]\n"
"    adds    r0, r0, #1\n"
"    bne     loc_fc068a34\n"
"    mov     r0, r8\n"
"    bl      sub_fc31a9c2\n"
"    ldr     r1, [r7, #0x1c]\n"
"    bl      sub_fc0713d4\n"
"    ldr     r1, [r7, #0x14]\n"
"    cmp     r1, #0\n"
"    beq     loc_fc068a72\n"
"    add     sp, #0x3c\n"
"    ldr     r0, =0x09200001\n"
"    pop.w   {r4, r5, r6, r7, r8, sb, lr}\n"
"    bx      r1\n"
"loc_fc068a34:\n"
"    ldr     r0, =0x00150a30\n"
"    movs    r2, #0x20\n"
"    mov     r1, r8\n"
"    blx     sub_fc2b2a80\n" // j_dry_memcpy
// mod start: skip pre-allocation if write is ignored (remoteshoot)
"    ldr     r3, =current_write_ignored\n"
"    ldr     r3, [r3]\n"
"    cbnz    r3, loc_C\n"
// mod end
"    ldr     r0, [r4, #0x4c]\n"
"    lsls    r0, r0, #0x18\n"
"    bpl     loc_fc068a54\n"
"    ldr     r1, [r4, #8]\n"
"    mov     r0, r5\n"
"    bl      sub_fc31ae90\n"
"    cbnz    r0, loc_fc068a54\n"
"    movs    r0, #7\n"
"    mov     r1, r4\n"
"    b       loc_fc068a6a\n"
"loc_fc068a54:\n"
"loc_C:\n"
"    ldr     r0, [r4, #0x4c]\n"
"    lsls    r0, r0, #0x19\n"
"    bmi     loc_fc068a5e\n"
"    ldr     r0, [r4, #4]\n"
"    cbz     r0, loc_fc068a66\n"
"loc_fc068a5e:\n"
"    movs    r0, #9\n"
"    mov     r1, r4\n"
"    bl      sub_fc068900\n"
"loc_fc068a66:\n"
"    movs    r0, #0\n"
"    mov     r1, r4\n"
"loc_fc068a6a:\n"
"    add     sp, #0x3c\n"
"    pop.w   {r4, r5, r6, r7, r8, sb, lr}\n"
"    ldr     pc, =0xfc068901\n" // tail-call sub_fc068900 (Thumb)
"loc_fc068a72:\n"
"    add     sp, #0x3c\n"
"    pop.w   {r4, r5, r6, r7, r8, sb, pc}\n"
".ltorg\n"
    );
}

// message 0-6 - filewrite chunks
// S120 1.01a 0xfc068dd7
void __attribute__((naked,noinline)) sub_fc068dd6_my() {
    asm volatile (
"    push.w  {r4, r5, r6, r7, r8, sb, sl, lr}\n"
"    mov     r5, r0\n"
"    ldr     r0, [r0]\n"
"    cmp     r0, #6\n"
"    bhi     loc_fc068dee\n"
"    add.w   r0, r5, r0, lsl #3\n"
"    ldrd    r7, r6, [r0, #0x14]\n"
"    cbnz    r6, loc_fc068e02\n"
"    b       loc_fc068dfc\n"
"loc_fc068dee:\n"
"    movw    r2, #0x34a\n"
"    ldr     r1, =0xfc068d04\n" // *"dwFWrite.c" (was subw r1, pc, #0xf0)
"    movs    r0, #0\n"
"    blx     sub_fc2b2a88\n" // j_DebugAssert
"loc_fc068dfc:\n"
"    movs    r0, #7\n"
"    mov     r1, r5\n"
"    b       loc_fc068e70\n"
"loc_fc068e02:\n"
"    ldr.w   sl, =0x00022458\n"
"    mov.w   sb, #0x1000000\n"
"    mov     r4, r6\n"
"loc_fc068e0c:\n"
"    ldr     r0, [r5, #4]\n"
"    cmp     r4, sb\n"
"    mov     r1, sb\n"
"    bhi     loc_fc068e16\n"
"    mov     r1, r4\n"
"loc_fc068e16:\n"
"    lsls    r2, r0, #8\n"
"    beq     loc_fc068e28\n"
"    bic     r0, r0, #0xff000000\n"
"    rsb.w   r0, r0, #0x1000000\n"
"    cmp     r1, r0\n"
"    bls     loc_fc068e28\n"
"    mov     r1, r0\n"
"loc_fc068e28:\n"
"    ldr.w   r0, [sl, #4]\n"
"    mov     r8, r1\n"
"    mov     r2, r1\n"
"    mov     r1, r7\n"
"    bl      fwt_write\n" // + replaces sub_fc31ad7e (j_Write_FW)
"    ldr     r1, [r5, #4]\n"
"    cmp     r8, r0\n"
"    add     r1, r0\n"
"    str     r1, [r5, #4]\n"
"    beq     loc_fc068e50\n"
"    adds    r0, r0, #1\n"
"    bne     loc_fc068e48\n"
"    ldr     r0, =0x09200005\n"
"    b       loc_fc068e4c\n"
"loc_fc068e48:\n"
"    ldr     r0, =0x09200005\n"
"    adds    r0, #0x10\n"
"loc_fc068e4c:\n"
"    str     r0, [r5, #0x10]\n"
"    b       loc_fc068dfc\n"
"loc_fc068e50:\n"
"    subs    r4, r4, r0\n"
"    cmp     r4, r6\n"
"    add     r7, r0\n"
"    blo     loc_fc068e66\n"
"    movw    r2, #0x375\n"
"    ldr     r1, =0xfc068d04\n" // *"dwFWrite.c" (was subw r1, pc, #0x15c)
"    movs    r0, #0\n"
"    blx     sub_fc2b2a88\n" // j_DebugAssert
"loc_fc068e66:\n"
"    cmp     r4, #0\n"
"    bne     loc_fc068e0c\n"
"    ldr     r0, [r5]\n"
"    mov     r1, r5\n"
"    adds    r0, r0, #1\n"
"loc_fc068e70:\n"
"    pop.w   {r4, r5, r6, r7, r8, sb, sl, lr}\n"
"    ldr     pc, =0xfc068901\n" // tail-call sub_fc068900 (Thumb)
".ltorg\n"
    );
}

// message 7 - close
// S120 1.01a 0xfc068a79
void __attribute__((naked,noinline)) sub_fc068a78_my() {
    asm volatile (
"    push    {r4, r5, r6, lr}\n"
"    mov     r4, r0\n"
"    ldr     r0, [r0, #0x4c]\n"
"    ldr     r5, =0x00022458\n"
"    sub     sp, #0x38\n"
"    lsls    r0, r0, #0x1e\n"
"    bpl     loc_fc068b5c\n"
"    ldr     r0, [r5, #4]\n"
"    adds    r1, r0, #1\n"
"    beq     loc_fc068aaa\n"
"    ldr     r6, =0x09200001\n"
"    ldr     r1, [r4, #0x54]\n"
"    adds    r6, r6, #2\n"
"    cmp     r1, #1\n"
"    bne     loc_fc068a9c\n"
// mod start: skip special close if write is ignored
"    ldr     r3, =current_write_ignored\n"
"    ldr     r3, [r3]\n"
"    cbnz    r3, loc_D\n"
// mod end
"    bl      sub_fc31acda\n"
"    b       loc_fc068aa0\n"
"loc_fc068a9c:\n"
"loc_D:\n"
"    bl      fwt_close\n" // + replaces sub_fc31acd8 (j_Close_FW)
"loc_fc068aa0:\n"
"    cbz     r0, loc_fc068aa4\n"
"    str     r6, [r4, #0x10]\n"
"loc_fc068aa4:\n"
"    mov.w   r0, #-1\n"
"    str     r0, [r5, #4]\n"
"loc_fc068aaa:\n"
"    add.w   r6, r4, #0x58\n"
"    ldr     r0, [r4, #0x10]\n"
"    lsls    r0, r0, #0x1f\n"
"    bne     loc_fc068b4e\n"
"    ldr     r0, [r4, #0x4c]\n"
"    lsls    r1, r0, #0x1f\n"
"    beq     loc_fc068ad6\n"
"    movw    r0, #0x81ff\n"
"    str     r0, [sp, #0x20]\n"
"    movs    r0, #0x20\n"
"    str     r0, [sp, #0x24]\n"
"    ldr     r0, [r4, #4]\n"
"    str     r0, [sp, #0x28]\n"
"    ldr     r0, [r4, #0xc]\n"
"    str     r0, [sp, #0x2c]\n"
"    ldr     r0, [r4, #0xc]\n"
"    str     r0, [sp, #0x30]\n"
"    ldr     r0, [r4, #0xc]\n"
"    str     r0, [sp, #0x34]\n"
"    b       loc_fc068af8\n"
"loc_fc068ad6:\n"
"    lsls    r0, r0, #0x1b\n"
"    bpl     loc_fc068af8\n"
"    add     r1, sp, #0x20\n"
"    mov     r0, r6\n"
"    bl      sub_fc0fc7ec\n"
"    cbnz    r0, loc_fc068af0\n"
"    movs    r0, #0\n"
"    movw    r2, #0x3bc\n"
"    ldr     r1, =0xfc068d04\n" // *"dwFWrite.c"
"    blx     sub_fc2b2a88\n" // j_DebugAssert
"loc_fc068af0:\n"
"    ldr     r0, [sp, #0x28]\n"
"    ldr     r1, [r4, #4]\n"
"    add     r0, r1\n"
"    str     r0, [sp, #0x28]\n"
"loc_fc068af8:\n"
"    ldr     r0, [r4, #0x4c]\n"
"    lsls    r0, r0, #0x19\n"
"    bmi     loc_fc068b06\n"
"    add     r1, sp, #0x20\n"
"    mov     r0, r6\n"
"    bl      sub_fc0fc862\n"
"loc_fc068b06:\n"
"    ldr     r0, [r4, #0x4c]\n"
"    lsls    r0, r0, #0x1a\n"
"    bpl     loc_fc068b4e\n"
"    movs    r2, #0x20\n"
"    mov     r1, r6\n"
"    mov     r0, sp\n"
"    blx     sub_fc2b2a80\n" // j_dry_memcpy
"    mov     r0, sp\n"
"    bl      _strlen\n"
"    add     r0, sp, r0\n"
"    movs    r1, #0x54\n"
"    strb    r1, [r0, #-0x3]!\n"
"    movs    r1, #0x4d\n"
"    strb    r1, [r0, #1]\n"
"    movs    r1, #0x50\n"
"    strb    r1, [r0, #2]\n"
"    mov     r1, sp\n"
"    mov     r0, r6\n"
"    bl      sub_fc0cb356\n"
"    cbnz    r0, loc_fc068b42\n"
"    movs    r0, #0\n"
"    movw    r2, #0x167\n"
"    ldr     r1, =0xfc068d04\n" // *"dwFWrite.c"
"    blx     sub_fc2b2a88\n" // j_DebugAssert
"loc_fc068b42:\n"
"    mov     r0, sp\n"
"    bl      sub_fc0fcb54\n"
"    mov     r0, r6\n"
"    bl      sub_fc0fcb54\n"
"loc_fc068b4e:\n"
"    mov     r0, r6\n"
"    bl      sub_fc31a9c2\n"
"    ldr     r1, [r5, #0x1c]\n"
"    bl      sub_fc0713d4\n"
"    b       loc_fc068b60\n"
"loc_fc068b5c:\n"
"    ldr     r0, [r5, #0x1c]\n"
"    blx     r0\n"
"loc_fc068b60:\n"
"    ldr     r1, [r5, #0x14]\n"
"    cmp     r1, #0\n"
"    beq     loc_fc068b6a\n"
"    ldr     r0, [r4, #0x10]\n"
"    blx     r1\n"
"loc_fc068b6a:\n"
"    add     sp, #0x38\n"
"    pop     {r4, r5, r6, pc}\n"
".ltorg\n"
    );
}
