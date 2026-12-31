/*
 * Phase 3 Step 1: Minimal LED blinker DISKBOOT.BIN for Canon PowerShot S120 (1.01a)
 *
 * Verifies:
 *   1. FAT32 BOOTDISK (offset 0x1E0) + Lock switch boot path
 *   2. dancingbits v11 encoding (table [0,2,6,3,1,4,7,5] @ 0xFC00432C)
 *   3. ARMv7-R Thumb-2 native code execution at MEMBASEADDR = 0x8000
 *   4. Green status LED GPIO address 0xD20B0994 (pin 0x65 from LEDDrv @ 0xFC081C26)
 *
 * Completely non-destructive: only toggles the green status LED GPIO, never writes Flash.
 */

#define LED_PR      0xD20B0994U
#define LED_ON_VAL  0x004D0002U
#define LED_OFF_VAL 0x004C0003U

static void delay_loop(unsigned int count) {
    for (volatile unsigned int i = 0; i < count; ++i) {
        __asm__ volatile("nop");
    }
}

void __attribute__((noreturn)) my_restart(void) {
    // Allow short-press boot flag (verified @ 0xFC0D5C6C on S120 1.01a)
    *(volatile unsigned int *)0x00004FFCU = 0x12345678U;

    volatile unsigned int *led = (volatile unsigned int *)LED_PR;

    // Blink green status LED 5 times cleanly
    for (int k = 0; k < 5; ++k) {
        *led = LED_ON_VAL;
        delay_loop(3500000U);
        *led = LED_OFF_VAL;
        delay_loop(3500000U);
    }

    // Hold steady ON briefly, then OFF and halt
    *led = LED_ON_VAL;
    delay_loop(7000000U);
    *led = LED_OFF_VAL;

    while (1) {
        __asm__ volatile("nop");
    }
}
