// S120 1.01a — manually verified RAM/ROM variables

#include "stubs_asm.h"

DEF(levent_table                  ,0xfc6082a0) // Verified: PressRecButton (0x1001), PressPBButton (0x1003)
DEF(focus_len_table               ,0xfdf2be38) // Verified: 128 entries, 5200..26000 (5.2-26.0mm)

DEF(current_fb_d                  ,0x0000faf8+0x24) // Verified @0xfc1a8a0e
DEF(current_viewport_buffer       ,0x000087e8+0x38) // Verified @0xfc13640c
DEF(viewport_buffers              ,0xfc596684)      // Verified: 4 buffers starting at 0x43115100, stride 0xae800

DEF(simple_movie_status           ,0x0000bac0+0x80+0x0c) // task_MovieRecord @0xfc144ab4
DEF(zoom_status                   ,0x0000f7a4)           // Verified @0xfc1a745c (0xf7c4 - 0x20)
DEF(dial_positions                ,0x0000fcd0)           // Verified @0xfc071212
DEF(recreview_hold                ,0x00008e90)           // Verified @0xfc2f9a52 (0x8eb0 - 0x80 + 0x60)

FAKEDEF(canon_shoot_menu_active   ,1)                    // Standard for DIGIC 6
