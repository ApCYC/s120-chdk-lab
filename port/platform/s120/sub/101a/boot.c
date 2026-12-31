#include "lolevel.h"
#include "platform.h"
#include "core.h"
#include "dryos31.h"
#include "gui_draw.h"
#include "asmsafe.h"

#define offsetof(TYPE, MEMBER) ((int) &((TYPE *)0)->MEMBER)

const char * const new_sa = &_end;
extern volatile int jogdial_stopped;

extern void task_InitFileModules();

/*----------------------------------------------------------------------
    spytask
-----------------------------------------------------------------------*/
void spytask(long ua, long ub, long uc, long ud, long ue, long uf)
{
    (void)ua; (void)ub; (void)uc; (void)ud; (void)ue; (void)uf;
    core_spytask();
}

void CreateTask_spytask()
{
    _CreateTask("SpyTask", 0x19, 0x2000, spytask, 0);
}

/*----------------------------------------------------------------------
    boot() — S120 1.01a (verbatim from 0xfc02000c)
-----------------------------------------------------------------------*/
void __attribute__((naked,noinline)) boot() {
    asm volatile (
"    ldr.w   sp, =0x80010000\n"
"    bl      sub_fc020064\n"
"    ldr     r2, =0xc0242010\n"
"    ldr     r1, [r2]\n"
"    orr     r1, r1, #1\n"
"    str     r1, [r2]\n"
"    ldr     r0, =0xfcc285cc\n"   // RAM code source in ROM
"    ldr     r1, =0x010c1000\n"   // RAM code dest start
"    ldr     r3, =0x010df4e0\n"   // RAM code dest end
"loc_fc020024:\n"
"    cmp     r1, r3\n"
"    itt     lo\n"
"    ldrlo   r2, [r0], #4\n"
"    strlo   r2, [r1], #4\n"
"    blo     loc_fc020024\n"

// Install CreateTask patch at 0x010c5238 (hook_CreateTask)
"    adr     r0, patch_CreateTask\n"
"    ldr     r1, =hook_CreateTask\n"
"    add     r2, r0, #8\n"
"task_hook_loop:\n"
"    ldrh    r3, [r0], #2\n"
"    strh    r3, [r1], #2\n"
"    cmp     r0, r2\n"
"    blo     task_hook_loop\n"

"    ldr     r0, =0x010c1000\n"
"    ldr     r1, =0x0001e4e0\n"
"    bl      sub_fc12f66e\n"      // cache clean/flush
"    ldr     r0, =0xfcbfd1e8\n"   // RAM data source in ROM
"    ldr     r1, =0x00008000\n"   // RAM data dest start
"    ldr     r3, =0x000333e4\n"   // RAM data dest end
"loc_fc020040:\n"
"    cmp     r1, r3\n"
"    itt     lo\n"
"    ldrlo   r2, [r0], #4\n"
"    strlo   r2, [r1], #4\n"
"    blo     loc_fc020040\n"
"    ldr     r3, =0x000333e4\n"   // BSS start
"    ldr     r1, =0x0030ba30\n"   // BSS end (MEMISOSTART)
"    mov.w   r2, #0\n"
"loc_fc020056:\n"
"    cmp     r3, r1\n"
"    it      lo\n"
"    strlo   r2, [r3], #4\n"
"    blo     loc_fc020056\n"

"    blx     patch_mzrm_sendmsg\n"

"    b.w     sub_fc0632cc_my\n"

"patch_CreateTask:\n"
"    ldr.w   pc, [pc, #0]\n"
"    .long   CreateTask_my + 1\n"
    );
}

/*************************************************************/
/* mzrm_sendmsg logging hook for Ximr RGBA CHDK UI overlay   */
/*************************************************************/
void __attribute__((naked,noinline))
debug_logging_my(char* fmt, ...)
{
    (void)fmt;
    asm volatile (
"    ldr     r0, =mzrm_sendmsg_ret_adr\n"
"    cmp     r0, lr\n"
"    beq     chk_msg_type\n"
"exit_debug_logging_my:\n"
"    bx      lr\n"

"chk_msg_type:\n"
"    ldr     r1, [r11]\n"         // message type
"    cmp     r1, #0x1d\n"         // XimrExe
"    bne     exit_debug_logging_my\n"
"do_ui_update:\n"
"    ldr     r0, [r11, #0x0c]\n"  // Ximr context pointer
"    b       update_ui\n"
    );
}

void patch_mzrm_sendmsg()
{
    extern int debug_logging_flag;
    extern void (*debug_logging_ptr)(char* fmt, ...);

    debug_logging_flag = 0x200;
    debug_logging_ptr = debug_logging_my;
}

/*************************************************************/
/* CreateTask_my — Stage 3C: CaptSeq, ExpDrv, InitFileModules, FileWrite */
/*************************************************************/
void __attribute__((naked,noinline)) CreateTask_my() {
    asm volatile (
"    push    {r0}\n"

"    ldr     r0, =task_CaptSeq\n"
"    cmp     r0, r3\n"
"    itt     eq\n"
"    ldreq   r3, =capt_seq_task\n"
"    orreq   r3, #1\n"
"    beq     exitHook\n"

"    ldr     r0, =task_ExpDrv\n"
"    cmp     r0, r3\n"
"    itt     eq\n"
"    ldreq   r3, =exp_drv_task\n"
"    orreq   r3, #1\n"
"    beq     exitHook\n"

"    ldr     r0, =task_InitFileModules\n"
"    cmp     r0, r3\n"
"    itt     eq\n"
"    ldreq   r3, =init_file_modules_task\n"
"    orreq   r3, #1\n"
"    beq     exitHook\n"

"    ldr     r0, =task_FileWrite\n"
"    cmp     r0, r3\n"
"    itt     eq\n"
"    ldreq   r3, =filewritetask\n"
"    orreq   r3, #1\n"
"    beq     exitHook\n"

"exitHook:\n"
"    pop     {r0}\n"
// Overwritten 8 bytes of CreateTask @ 0x010c5238:
"    stmdb   sp!, {r1, r2, r3, r4, r5, r6, r7, r8, r9, lr}\n"
"    mov     r4, r0\n"
"    ldr     r0, =0x00008158\n"
"    ldr.w   pc, =(hook_CreateTask + 8 + 1)\n"
".ltorg\n"
    );
}

// S120 1.01a 0xfc0632cc
void __attribute__((naked,noinline)) sub_fc0632cc_my() {
    // Power button GPIO 0x97 (verified @ 0xfc074e30 -> sub_fc073fca -> 0xd20b0000 + 0x97*4)
    // Power-on mode flag RAM @ 0x9424+0x4 (verified @ 0xfc0772ce)
    if (*(int*)(0xd20b0000 + 0x97 * 4) & 0x10000) {
        // Power button not pressed -> playback mode
        *(int*)(0x9424 + 0x4) = 0x200000;
    } else {
        // Power button pressed -> rec mode
        *(int*)(0x9424 + 0x4) = 0x100000;
    }

    asm volatile (
"    push    {r4, lr}\n"
#if defined(CHDK_NOT_IN_CANON_HEAP)
"    ldr     r4, =0x0030ba30\n"
#else
"    ldr     r4, =new_sa\n"
"    ldr     r4, [r4]\n"
#endif
"    sub     sp, #0x78\n"
"    ldr     r0, =0x006ce000\n"
"    ldr     r1, =0x0008eb94\n"
"    subs    r0, r0, r4\n"
"    cmp     r0, r1\n"
"    bhs     loc_fc0632de\n"
"loc_fc0632dc:\n"
"    b       loc_fc0632dc\n"
"loc_fc0632de:\n"
"    ldr     r1, =0x00008074\n"
"    mov.w   r0, #0x80000\n"
"    str     r0, [r1]\n"
"    ldr     r1, =0x00008078\n"
"    ldr     r0, =0x42b21000\n"
"    str     r0, [r1]\n"
"    ldr     r1, =0x0000807c\n"
"    ldr     r0, =0x42b23000\n"
"    str     r0, [r1]\n"
"    movs    r1, #0x74\n"
"    add     r0, sp, #4\n"
"    blx     sub_fc2b2a90\n"      // j_bzero
"    add     r2, sp, #4\n"
"    ldr     r0, =0x0062e000\n"
"    mov.w   r1, #0xa0000\n"
"    stm     r2!, {r0, r1, r4}\n"
"    ldr     r1, =0x0062346c\n"
"    str     r0, [sp, #0x18]\n"
"    movs    r0, #0x22\n"
"    subs    r2, r1, r4\n"
"    str     r0, [sp, #0x1c]\n"
"    movs    r0, #0x98\n"
"    str     r0, [sp, #0x20]\n"
"    strd    r2, r1, [sp, #0x10]\n"
"    movw    r0, #0x1e8\n"
"    str     r0, [sp, #0x24]\n"
"    movs    r0, #0xfa\n"
"    str     r0, [sp, #0x28]\n"
"    movs    r0, #0xb6\n"
"    str     r0, [sp, #0x2c]\n"
"    movs    r0, #0x85\n"
"    str     r0, [sp, #0x30]\n"
"    movs    r0, #0x40\n"
"    str     r0, [sp, #0x34]\n"
"    movs    r0, #4\n"
"    str     r0, [sp, #0x38]\n"
"    movs    r0, #0\n"
"    str     r0, [sp, #0x3c]\n"
"    movs    r0, #0x10\n"
"    str     r0, [sp, #0x60]\n"
"    ldr     r1, =sub_fc06345d_my\n"
"    movs    r2, #0\n"
"    lsls    r0, r0, #8\n"
"    str     r0, [sp, #0x64]\n"
"    asrs    r0, r0, #4\n"
"    str     r0, [sp, #0x68]\n"
"    lsls    r0, r0, #5\n"
"    str     r0, [sp, #0x6c]\n"
"    add     r0, sp, #4\n"
"    blx     sub_fc2b1de8\n"
"    add     sp, #0x78\n"
"    pop     {r4, pc}\n"
".ltorg\n"
    );
}

// S120 1.01a 0xfc06345d
void __attribute__((naked,noinline)) sub_fc06345d_my() {
    asm volatile (
"    push    {r4, lr}\n"
"    ldr     r4, =0xfc063508\n"   // *"/_term"
"    bl      sub_fc064688\n"
"    ldr     r0, =0x000080ec\n"
"    ldr     r1, [r0]\n"
"    ldr     r0, =0x00008074\n"
"    ldr     r0, [r0]\n"
"    adds    r0, #0x10\n"
"    cmp     r1, r0\n"
"    bhs     loc_fc063478\n"
"    ldr     r0, =0xfc063518\n"   // *"USER_MEM size checking"
"    bl      sub_fc0634f0\n"      // err_init_task
"loc_fc063478:\n"
"    bl      sub_fc12f748\n"
"    ldr     r3, =0x80000800\n"
"    mov.w   r1, #-0x80000000\n"
"    mov.w   r2, #-0x11111112\n"
"loc_fc063486:\n"
"    stm     r1!, {r2}\n"
"    cmp     r1, r3\n"
"    blo     loc_fc063486\n"
"    bl      sub_fc12f75a\n"
"    bl      sub_fc12f804\n"
"    cmp     r0, #0\n"
"    bge     loc_fc06349e\n"
"    ldr     r0, =0xfc063534\n"   // *"dmSetup"
"    bl      sub_fc0634f0\n"
"loc_fc06349e:\n"
"    bl      sub_fc063cc8\n"
"    cmp     r0, #0\n"
"    bge     loc_fc0634ac\n"
"    ldr     r0, =0xfc06353c\n"   // *"termDriverInit"
"    bl      sub_fc0634f0\n"
"loc_fc0634ac:\n"
"    mov     r0, r4\n"
"    bl      sub_fc063d5c\n"
"    cmp     r0, #0\n"
"    bge     loc_fc0634bc\n"
"    ldr     r0, =0xfc06354c\n"   // *"termDeviceCreate"
"    bl      sub_fc0634f0\n"
"loc_fc0634bc:\n"
"    mov     r0, r4\n"
"    bl      sub_fc063694\n"
"    cmp     r0, #0\n"
"    bge     loc_fc0634cc\n"
"    ldr     r0, =0xfc063560\n"   // *"stdioSetup"
"    bl      sub_fc0634f0\n"
"loc_fc0634cc:\n"
"    bl      sub_fc0637d8\n"
"    cmp     r0, #0\n"
"    bge     loc_fc0634da\n"
"    ldr     r0, =0xfc06356c\n"   // *"stdlibSetup"
"    bl      sub_fc0634f0\n"
"loc_fc0634da:\n"
"    bl      sub_fc066ae0\n"
"    cmp     r0, #0\n"
"    bge     loc_fc0634e8\n"
"    ldr     r0, =0xfc063578\n"   // *"extlib_setup"
"    bl      sub_fc0634f0\n"
"loc_fc0634e8:\n"
"    pop.w   {r4, lr}\n"
"    b.w     sub_fc063862_my\n"
".ltorg\n"
    );
}

// S120 1.01a 0xfc063862
void __attribute__((naked,noinline)) sub_fc063862_my() {
    asm volatile (
"    push    {r3, lr}\n"
"    bl      sub_fc063964\n"
"    bl      sub_fc0d5c6c\n"
"    cbnz    r0, loc_fc063878\n"
"    bl      sub_fc07700c\n"      // IsNormalCameraMode_FW
"    cbz     r0, loc_fc063878\n"
"    movs    r0, #1\n"
"    b       loc_fc06387a\n"
"loc_fc063878:\n"
"    movs    r0, #0\n"
"loc_fc06387a:\n"
"    bl      sub_fc074e20_my\n"   // power-on mode & startup checks
"    cbnz    r0, loc_fc063886\n"
"    bl      sub_fc063952\n"
"loc_fc063884:\n"
"    b       loc_fc063884\n"
"loc_fc063886:\n"
"    blx     sub_fc2b1e40\n"
"    ldr     r1, =0x006ce000\n"
"    movs    r0, #0\n"
"    bl      sub_fc31f008\n"
"    blx     sub_fc2b2658\n"
"    movs    r3, #0\n"
"    str     r3, [sp]\n"
"    ldr     r3, =task_Startup_my\n"
"    movs    r2, #0\n"
"    movs    r1, #0x19\n"
"    ldr     r0, =0xfc0638b4\n"   // *"Startup"
"    blx     sub_fc2b2680\n"      // j_CreateTask
"    movs    r0, #0\n"
"    pop     {r3, pc}\n"
".ltorg\n"
    );
}

// S120 1.01a 0xfc074e20
void __attribute__((naked,noinline)) sub_fc074e20_my() {
    asm volatile (
"    push.w  {r2, r3, r4, r5, r6, r7, r8, lr}\n"
"    mov.w   r8, #0\n"
"    mov     r7, r0\n"
"    mov     r6, r8\n"
"    bl      sub_fc0772ca\n"
"    movs    r0, #0x97\n"
"    bl      sub_fc073fca\n"
"    movs    r4, #1\n"
"    bic.w   r5, r4, r0\n"
"    movs    r0, #0x98\n"
"    bl      sub_fc073fca\n"
"    bics    r4, r0\n"
"    cbz     r7, loc_fc074e4c\n"
"    orrs.w  r0, r5, r4\n"
//"    beq     loc_fc074e66\n"    // bypassed for CHDK boot
"loc_fc074e4c:\n"
"    bl      sub_fc0d5c6c\n"
"    movs    r3, #0\n"
"    mov     r2, r0\n"
"    strd    r8, r6, [sp]\n"
"    mov     r1, r4\n"
"    mov     r0, r5\n"
//"    bl      sub_fc0772ce\n"    // already set *(0x9424+4) in sub_fc0632cc_my
//"    bl      sub_fc0772cc\n"
"    movs    r0, #1\n"
"loc_fc074e66:\n"
"    pop.w   {r2, r3, r4, r5, r6, r7, r8, pc}\n"
".ltorg\n"
    );
}

// S120 1.01a 0xfc0637fd (task_Startup)
void __attribute__((naked,noinline)) task_Startup_my() {
    asm volatile (
"    push    {r4, lr}\n"
"    bl      sub_fc0d59e0\n"
"    bl      sub_fc063930\n"
"    bl      sub_fc063aa4\n"
"    bl      sub_fc130ae0\n"
//"    bl      sub_fc063afa\n"    // startdiskboot commented out to avoid boot loop
"    bl      sub_fc0acae6\n"      // SdPowerOff (for UHS SD detection; -0x4a before task_SD1stInit @0xfc0acb31)
"    bl      sub_fc0d5cca\n"
"    bl      sub_fc130c28\n"
"    bl      sub_fc063c08\n"
"    bl      sub_fc063a40\n"
"    bl      sub_fc130b1e\n"
"    bl      sub_fc0bfb48\n"
"    bl      sub_fc130c2e\n"
"    bl      sub_fc074d12_my\n"   // CreateTask PhySw
"    bl      CreateTask_spytask\n"
"    bl      sub_fc25924a\n"
"    bl      sub_fc130c44\n"
"    bl      sub_fc0d5734\n"
"    bl      sub_fc130928\n"
"    bl      sub_fc0d5b3c\n"
"    bl      sub_fc0d592e\n"
"    bl      sub_fc1308e8\n"
"    bl      sub_fc063c0c\n"
"    bl      sub_fc30f540\n"
"    bl      sub_fc1308bc\n"
"    pop.w   {r4, lr}\n"
"    b.w     sub_fc0d59b6\n"
".ltorg\n"
    );
}

// S120 1.01a 0xfc074d12 (taskcreate_physw)
void __attribute__((naked,noinline)) sub_fc074d12_my() {
    asm volatile (
"    push    {r3, r4, r5, lr}\n"
"    bl      sub_fc075e74\n"
"    bl      sub_fc076f96\n"      // IsFactoryMode_FW
"    cbnz    r0, loc_fc074d22\n"
"    bl      sub_fc075e18\n"      // OpLog.Start_FW
"loc_fc074d22:\n"
"    ldr     r4, =0x00008328\n"   // physw_run
"    ldr     r0, [r4, #4]\n"
"    cmp     r0, #0\n"
"    bne     loc_fc074d3e\n"
"    movs    r3, #0\n"
"    str     r3, [sp]\n"
"    ldr     r3, =mykbd_task\n"
"    movs    r1, #0x17\n"
"    ldr     r0, =0xfc074d6c\n"   // *"PhySw"
"    movw    r2, #0x2000\n"       // stack increased from 0x800 to 0x2000
"    blx     sub_fc2b2918\n"      // j_CreateTaskStrictly
"    str     r0, [r4, #4]\n"
"loc_fc074d3e:\n"
"    pop     {r3, r4, r5, pc}\n"
".ltorg\n"
    );
}

// S120 1.01a 0xfc0c2345 (task_InitFileModules)
void __attribute__((naked,noinline)) init_file_modules_task() {
    asm volatile (
"    push    {r4, r5, r6, lr}\n"
"    bl      sub_fc0e4524\n"
"    movs    r4, r0\n"
"    movw    r5, #0x5006\n"
"    beq     loc_fc0c235a\n"
"    movs    r1, #0\n"
"    mov     r0, r5\n"
"    bl      _PostLogicalEventToUI\n"
"loc_fc0c235a:\n"
"    bl      sub_fc0e4552\n"
"    bl      core_spytask_can_start\n"
"    cmp     r4, #0\n"
"    bne     loc_fc0c236e\n"
"    mov     r0, r5\n"
"    pop.w   {r4, r5, r6, lr}\n"
"    movs    r1, #0\n"
"    b.w     _PostLogicalEventToUI\n"
"loc_fc0c236e:\n"
"    pop     {r4, r5, r6, pc}\n"
".ltorg\n"
    );
}

// S120 1.01a 0xfc074ab9 (kbd_p2_f)
void __attribute__((naked,noinline)) kbd_p2_f_my() {
    asm volatile (
"    push.w  {r4, r5, r6, r7, r8, lr}\n"
"    ldr     r6, =0x00034c80\n"
"    sub     sp, #0x18\n"
"    add     r7, sp, #8\n"
"    subs    r6, #0xc\n"
"    b       loc_fc074afa\n"
"loc_fc074ac6:\n"
"    ldr     r1, =0x00034c80\n"
"    add     r3, sp, #8\n"
"    ldrb.w  r0, [sp, #4]\n"
"    add     r2, sp, #0x14\n"
"    subs    r1, #0x18\n"
"    bl      sub_fc077730\n"
"    cbnz    r0, loc_fc074ae0\n"
"    ldr     r1, [sp, #0x14]\n"
"    movs    r0, #0\n"
"    bl      sub_fc074a2a\n"
"loc_fc074ae0:\n"
"    movs    r0, #2\n"
"loc_fc074ae2:\n"
"    ldr.w   r1, [r7, r0, lsl #2]\n"
"    cbz     r1, loc_fc074af2\n"
"    ldr.w   r2, [r6, r0, lsl #2]\n"
"    bics    r2, r1\n"
"    str.w   r2, [r6, r0, lsl #2]\n"
"loc_fc074af2:\n"
"    subs    r0, r0, #1\n"
"    sxtb    r0, r0\n"
"    cmp     r0, #0\n"
"    bge     loc_fc074ae2\n"
"loc_fc074afa:\n"
"    ldr     r0, =0x00034c80\n"
"    add     r1, sp, #4\n"
"    subs    r0, #0xc\n"
"    bl      sub_fc0774a8\n"
"    cmp     r0, #0\n"
"    bne     loc_fc074ac6\n"
"    ldr.w   r8, =0x00034c80\n"
"    movs    r4, #0\n"
"loc_fc074b0e:\n"
"    movs    r5, #0\n"
"    ldr.w   r0, [r6, r4, lsl #2]\n"
"    ldr.w   r1, [r8, r4, lsl #2]\n"
"    ands    r0, r1\n"
"    str.w   r0, [r6, r4, lsl #2]\n"
"    b       loc_fc074b66\n"
"loc_fc074b20:\n"
"    lsrs    r0, r5\n"
"    lsls    r0, r0, #0x1f\n"
"    beq     loc_fc074b5e\n"
"    ldr     r1, =0x00034c80\n"
"    add.w   r0, r5, r4, lsl #5\n"
"    add     r3, sp, #8\n"
"    subs    r1, #0x18\n"
"    add     r2, sp, #0x14\n"
"    uxtb    r0, r0\n"
"    bl      sub_fc077730\n"
"    cbnz    r0, loc_fc074b42\n"
"    ldr     r1, [sp, #0x14]\n"
"    movs    r0, #1\n"
"    bl      sub_fc074a2a\n"
"loc_fc074b42:\n"
"    mov     r0, r4\n"
"    b       loc_fc074b5a\n"
"loc_fc074b46:\n"
"    ldr.w   r1, [r7, r0, lsl #2]\n"
"    cbz     r1, loc_fc074b56\n"
"    ldr.w   r2, [r6, r0, lsl #2]\n"
"    bics    r2, r1\n"
"    str.w   r2, [r6, r0, lsl #2]\n"
"loc_fc074b56:\n"
"    adds    r0, r0, #1\n"
"    sxtb    r0, r0\n"
"loc_fc074b5a:\n"
"    cmp     r0, #3\n"
"    blt     loc_fc074b46\n"
"loc_fc074b5e:\n"
"    ldr.w   r0, [r6, r4, lsl #2]\n"
"    adds    r5, r5, #1\n"
"    uxtb    r5, r5\n"
"loc_fc074b66:\n"
"    cmp     r0, #0\n"
"    bne     loc_fc074b20\n"
"    adds    r4, r4, #1\n"
"    sxtb    r4, r4\n"
"    cmp     r4, #3\n"
"    blt     loc_fc074b0e\n"
"    bl      sub_fc0773b2_my\n"
"    add     sp, #0x18\n"
"    pop.w   {r4, r5, r6, r7, r8, pc}\n"
".ltorg\n"
    );
}

// S120 1.01a 0xfc0773b2
void __attribute__((naked,noinline)) sub_fc0773b2_my() {
    asm volatile (
"    push    {r4, lr}\n"
"    ldr     r4, =0x00009424\n"
"    ldr     r0, [r4, #0x10]\n"
"    bl      sub_fc0780f6\n"
"    ldr     r0, [r4, #8]\n"
"    bl      sub_fc07806c\n"
"    bl      sub_fc0fb0a4\n"
"    ldr     r0, [r4, #0xc]\n"
"    bl      sub_fc077f88\n"
"    bl      handle_jogdial\n"
"    cmp     r0, #0\n"
"    beq     no_scroll\n"
"    bl      sub_fc07120e\n"
"no_scroll:\n"
"    pop     {r4, pc}\n"
".ltorg\n"
    );
}

/*************************************************************/
/* Custom transfer_src_overlay to bypass PhysicalVram ASSERT */
/*************************************************************/
// S120 1.01a 0xfc15136a
void __attribute__((naked,noinline)) transfer_src_overlay_my() {
    asm volatile (
"    push.w  {r4, r5, r6, r7, r8, lr}\n"
"    sub     sp, #0x38\n"
"    mov     r8, r0\n"
"    movs    r1, #0\n"
"    add     r0, sp, #8\n"
"    mov     r2, r1\n"
"    mov     r3, r1\n"
"    mov     r4, r1\n"
"    stm     r0!, {r1, r2, r3, r4}\n"
"    mov     r0, r1\n"
"    bl      sub_fc151338\n"
"    str     r0, [sp, #0x30]\n"
"    movs    r0, #1\n"
"    bl      sub_fc151338\n"
"    str     r0, [sp, #0x34]\n"
"    bl      sub_fc168d0e\n"
"    movs    r4, #0\n"
"    add     r7, sp, #0x30\n"
"    mov     r6, r4\n"
"    add     r5, sp, #0x18\n"
"loc_fc15139a:\n"
"    ldr.w   r0, [r7, r4, lsl #2]\n"
"    lsls    r1, r0, #0x1f\n"
"    bne     loc_fc1513a6\n"
"    ldr     r1, [r0, #0x2c]\n"
"    cbnz    r1, loc_fc1513ac\n"
"loc_fc1513a6:\n"
"    str.w   r6, [r5, r4, lsl #2]\n"
"    b       loc_fc1513da\n"
"loc_fc1513ac:\n"
"    add     r1, sp, #0x20\n"
"    add.w   r1, r1, r4, lsl #3\n"
"    str.w   r1, [r5, r4, lsl #2]\n"
"    ldr     r0, [r0]\n"
"    str     r0, [r1]\n"
"    ldr.w   r0, [r7, r4, lsl #2]\n"
"    ldr     r0, [r0, #0x30]\n"
"    cmp     r0, #1\n"
"    bne     loc_fc1513d4\n"
"    bl      sub_fc319412\n"
"    cbnz    r0, loc_fc1513d4\n"
"    ldr.w   r1, [r5, r4, lsl #2]\n"
"    movs    r0, #1\n"
"    str     r0, [r1, #4]\n"
"    b       loc_fc1513da\n"
"loc_fc1513d4:\n"
"    ldr.w   r0, [r5, r4, lsl #2]\n"
"    str     r6, [r0, #4]\n"
"loc_fc1513da:\n"
"    adds    r4, r4, #1\n"
"    cmp     r4, #2\n"
"    blt     loc_fc15139a\n"
"    ldr     r0, [sp, #0x18]\n"
"    cbnz    r0, loc_fc1513f0\n"
"    movs    r0, #0\n"
"    movw    r2, #0x6f2\n"
"    ldr     r1, =0xfc1515ac\n"   // *"VramTransferManager.c"
"    blx     sub_fc2b2a88\n"      // j_DebugAssert
"loc_fc1513f0:\n"
"    ldr     r0, =0x0000c884\n"
"    add.w   r1, r0, #0x38\n"
"    ldr     r3, [r0, #8]\n"
"    movs    r0, #0\n"
"    ldr.w   r2, [r1, r8, lsl #2]\n"
"    strd    r2, r3, [sp]\n"
"    ldrd    r1, r2, [sp, #0x18]\n"
"    add     r3, sp, #8\n"
"    bl      sub_fc1a93e0_my\n"
"    add     sp, #0x38\n"
"    pop.w   {r4, r5, r6, r7, r8, pc}\n"
".ltorg\n"
    );
}

// S120 1.01a 0xfc1a93e0 (PhysicalVram.c)
void __attribute__((naked,noinline)) sub_fc1a93e0_my() {
    asm volatile (
"    push.w  {r0, r1, r2, r3, r4, r5, r6, r7, r8, sb, sl, fp, lr}\n"
"    sub     sp, #0x94\n"
"    ldr     r0, [sp, #0x98]\n"
"    ldr     r1, [r0, #4]\n"
"    ldr     r0, [sp, #0x9c]\n"
"    ldr     r0, [r0, #4]\n"
"    orrs.w  r2, r1, r0\n"
"    bne     loc_fc1a93f8\n"
"    movs    r4, #2\n"
"    b       loc_fc1a9410\n"
"loc_fc1a93f8:\n"
"    cmp     r1, #1\n"
"    bne     loc_fc1a940e\n"
"    cbnz    r0, loc_fc1a9402\n"
"    movs    r4, #3\n"
"    b       loc_fc1a9410\n"
"loc_fc1a9402:\n"
"    cmp     r0, #1\n"
"    bne     loc_fc1a940a\n"
"    movs    r4, #4\n"
"    b       loc_fc1a9410\n"
"loc_fc1a940a:\n"
"    movs    r4, #1\n"
"    b       loc_fc1a9410\n"
"loc_fc1a940e:\n"
"    movs    r4, #0\n"
"loc_fc1a9410:\n"
"    bl      sub_fc13a486\n"
"    bl      sub_fc13ab4e\n"
"    movw    r3, #0x21c\n"
"    movw    r2, #0x3c0\n"
"    ldr     r1, =0x41815800\n"
"    strd    r2, r3, [sp]\n"
"    ldr     r3, =0x01000102\n"
"    ldr     r2, =0x41991300\n"
"    str     r0, [sp, #0x90]\n"
"    add     r0, sp, #0x3c\n"
"    bl      sub_fc3476e6\n"
"    cmp     r4, #1\n"
"    beq     loc_fc1a943e\n"
"    cmp     r4, #3\n"
"    beq     loc_fc1a943e\n"
"    cmp     r4, #4\n"
"    bne     sub_fc1a953a\n"
"loc_fc1a943e:\n"
"    ldr     r0, [sp, #0x90]\n"
"    cmp     r0, #0x10\n"
"    bhs     loc_fc1a94d4\n"
"    tbb     [pc, r0]\n"
"branchtable_fc1a9448:\n"
"    .byte((loc_fc1a94d4 - branchtable_fc1a9448) / 2)\n"
"    .byte((loc_fc1a9458 - branchtable_fc1a9448) / 2)\n"
"    .byte((loc_fc1a9458 - branchtable_fc1a9448) / 2)\n"
"    .byte((loc_fc1a94de - branchtable_fc1a9448) / 2)\n"
"    .byte((loc_fc1a94d4 - branchtable_fc1a9448) / 2)\n"
"    .byte((loc_fc1a94de - branchtable_fc1a9448) / 2)\n"
"    .byte((loc_fc1a9484 - branchtable_fc1a9448) / 2)\n"
"    .byte((loc_fc1a9484 - branchtable_fc1a9448) / 2)\n"
"    .byte((loc_fc1a9458 - branchtable_fc1a9448) / 2)\n"
"    .byte((loc_fc1a9458 - branchtable_fc1a9448) / 2)\n"
"    .byte((loc_fc1a94d4 - branchtable_fc1a9448) / 2)\n"
"    .byte((loc_fc1a94d4 - branchtable_fc1a9448) / 2)\n"
"    .byte((loc_fc1a94d4 - branchtable_fc1a9448) / 2)\n"
"    .byte((loc_fc1a94d4 - branchtable_fc1a9448) / 2)\n"
"    .byte((loc_fc1a9484 - branchtable_fc1a9448) / 2)\n"
"    .byte((loc_fc1a9484 - branchtable_fc1a9448) / 2)\n"
".align 1\n"
"loc_fc1a9458:\n"
"    b       sub_fc1a9458\n"
"loc_fc1a9484:\n"
"    b       sub_fc1a9484\n"
"loc_fc1a94d4:\n"
// Bypass PhysicalVram.c ASSERT and return cleanly
"    add     sp, #0xa4\n"
"    pop.w   {r4, r5, r6, r7, r8, r9, r10, r11, pc}\n"
"loc_fc1a94de:\n"
"    b       sub_fc1a94de\n"
".ltorg\n"
    );
}
