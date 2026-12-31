// S120
#ifndef PLATFORM_KBD_H
#define PLATFORM_KBD_H

// platform specific keyboard defines, see core/kbd_common.c for documentation

#define SD_READONLY_FLAG    0x20000000 // Found @0xfc597134, levent 0x20a
#define SD_READONLY_IDX     1

#define USB_MASK            0x10000000 // Found @0xfc597164, levent 0x202
#define USB_IDX             2

#define BATTCOVER_FLAG      0x00000200 // Found @0xfc597144, levent 0x205
#define BATTCOVER_IDX       2

// Keys in physw_status[0], excluding KEY_POWER (0x00020000)
#define KEYS_MASK0 (0x000D07FE)
#define KEYS_MASK1 (0x00000000)
#define KEYS_MASK2 (0x00000000)

#endif
