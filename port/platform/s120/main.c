#include "lolevel.h"
#include "platform.h"
#include "core.h"
#include "keyboard.h"

extern long link_bss_start;
extern long link_bss_end;
extern void boot();

void startup()
{
    long *bss = &link_bss_start;

    // sanity check
    if ((long)&link_bss_end > (MEMISOSTART + MEMISOSIZE)) {
        #define LED_PR 0xd20b0994
        #define XDELAY 4000000
        int j = 1000;
        while (j-- > 0) {
            int i;
            *(volatile int*)LED_PR = 0x4d0002;
            for (i = 0; i < XDELAY / 10; i++) asm volatile("nop\n");
            *(volatile int*)LED_PR = 0x4c0003;
            for (i = 0; i < XDELAY; i++) asm volatile("nop\n");
        }
        shutdown();
    }

    // initialize .bss segment
    while (bss < &link_bss_end)
        *bss++ = 0;
    boot();
}

// Conversion factor lens FL --> 35mm equiv S120
// lens      35mm     CF
// 5.2       24       (24 / 5.2) * 52 = 240 (min FL)
// 26.0      120      (120 / 26.0) * 52 = 240 (max FL)

#define CF_EFL      240
#define CF_EFL_DIV  52
#define NUM_FL      128 // S120 1.01a @ 0xfdf2be38 (5200..26000)
#define NUM_DATA    2

extern int focus_len_table[NUM_FL * NUM_DATA];
const int zoom_points = NUM_FL;

int get_effective_focal_length(int zp)
{
    return (CF_EFL * get_focal_length(zp)) / CF_EFL_DIV;
}

int get_focal_length(int zp)
{
    if (zp < 0) zp = 0;
    else if (zp >= NUM_FL) zp = NUM_FL - 1;
    return focus_len_table[zp * NUM_DATA];
}

int get_zoom_x(int zp)
{
    return get_focal_length(zp) * 10 / focus_len_table[0];
}

// Battery voltage thresholds (Canon NB-6LH, 3.7V Li-ion)
long get_vbatt_min() { return 3400; }
long get_vbatt_max() { return 4150; }
