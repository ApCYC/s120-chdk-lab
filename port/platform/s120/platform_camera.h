// Camera - s120 - platform_camera.h
// Stage 3A experimental port based on g16 (DIGIC 6 / DryOS R52)

    #define CAM_AV_OVERRIDE_IRIS_FIX            1
    #define CAM_HAS_ND_FILTER                   1           // Camera has built-in ND filter (in addition to iris)
    #undef  CAM_KEY_PRESS_DELAY
    #define CAM_KEY_PRESS_DELAY                 60          // delay after a press

    #define CAM_ADJUSTABLE_ALT_BUTTON           1
    #define CAM_ALT_BUTTON_NAMES                { "Video",   "Playback",   "RingFunc" }
    #define CAM_ALT_BUTTON_OPTIONS              { KEY_VIDEO, KEY_PLAYBACK, KEY_PRINT }

    #define CAM_DRIVE_MODE_FROM_TIMER_MODE      1

    #define SHORTCUT_TOGGLE_HISTO               KEY_DUMMY
    #define SHORTCUT_TOGGLE_ZEBRA               KEY_DUMMY

    #define CAM_DRYOS                           1
    #define CAM_DRYOS_2_3_R39                   1
    #define CAM_DRYOS_2_3_R47                   1
    #define CAM_PROPSET                         6

    #define CAM_HAS_CMOS                        1
    #define CAM_HAS_NATIVE_ND_FILTER            1

    #undef  CAM_CHDK_HAS_EXT_VIDEO_MENU
    #undef  CAM_CAN_UNLOCK_OPTICAL_ZOOM_IN_VIDEO
    #define CAM_HAS_VIDEO_BUTTON                1
    #undef  CAM_VIDEO_CONTROL

    #define CAM_HAS_JOGDIAL                     1
    #undef  CAM_USE_ZOOM_FOR_MF

    #undef  CAM_UNCACHED_BIT
    #define CAM_UNCACHED_BIT                    0x40000000

    // S120 lens: 5.2 - 26.0mm f/1.8 - f/5.7 (24 - 120mm equiv)
    #define CAM_DNG_LENS_INFO                   { 52,10,260,10,18,10,57,10 }
    #define cam_CFAPattern                      0x02010100
    #define CAM_DNG_EXPOSURE_BIAS               0,1

    // Same 1/1.7" 12MP CMOS sensor family as G16 (to be refined from S120 CR2 in Stage 3C)
    #define cam_CalibrationIlluminant1          17
    #define CAM_COLORMATRIX1                    \
      9249, 10000, -4361, 10000 ,  549, 10000, \
     -2474, 10000,  9924, 10000,  2983, 10000, \
      -142, 10000,   935, 10000,  6104, 10000

    #define cam_CalibrationIlluminant2          21
    #define CAM_COLORMATRIX2                    \
      8020, 10000,  -2687, 10000,  -682, 10000, \
     -3704, 10000,  11879, 10000,  2052, 10000, \
      -965, 10000,   1921, 10000,  5556, 10000

    #define CAM_RAW_ROWPIX                      4192
    #define CAM_RAW_ROWS                        3062

    #define CAM_JPEG_WIDTH                      4000
    #define CAM_JPEG_HEIGHT                     3000

    #define CAM_ACTIVE_AREA_X1                  96
    #define CAM_ACTIVE_AREA_Y1                  18
    #define CAM_ACTIVE_AREA_X2                  4168
    #define CAM_ACTIVE_AREA_Y2                  3062

    #define PARAM_CAMERA_NAME                   3
    #define CAM_FILE_COUNTER_IS_VAR             1
    #undef  CAM_SENSOR_BITS_PER_PIXEL
    #define CAM_SENSOR_BITS_PER_PIXEL           12

    #define CAM_EXT_TV_RANGE                    1

    #undef  CAM_HAS_ERASE_BUTTON
    #define CAM_SHOW_OSD_IN_SHOOT_MENU          1

    #define DRAW_ON_ACTIVE_BITMAP_BUFFER_ONLY   1
    #define CAM_HAS_DISPLAY_REFRESH_FLAG        1
    #undef  CAM_BITMAP_WIDTH
    #undef  CAM_BITMAP_HEIGHT
    #undef  CAM_SCREEN_WIDTH
    #undef  CAM_SCREEN_HEIGHT
    #define CAM_BITMAP_WIDTH                    360
    #define CAM_BITMAP_HEIGHT                   240
    #define CAM_SCREEN_WIDTH                    360
    #define CAM_SCREEN_HEIGHT                   240

    #undef  EDGE_HMARGIN
    #define EDGE_HMARGIN                        10

    // Disabled for Stage 3A minimal boot test (will enable in Stage 3C)
    #undef  CAM_HAS_FILEWRITETASK_HOOK
    #undef  CAM_HOTSHOE_OVERRIDE
    #undef  CAM_DATE_FOLDER_NAMING

    #define CAM_ZEBRA_NOBUF                     1

    #undef  CAMERA_MIN_DIST
    #define CAMERA_MIN_DIST                     100
    #undef  CAMERA_MAX_DIST
    #define CAMERA_MAX_DIST                     1550000

    #define CAM_SIMPLE_MOVIE_STATUS             1

    #undef  CAM_USB_EVENTID
    #define CAM_USB_EVENTID                     0x202

    #define CAM_HAS_MOVIE_DIGEST_MODE           1
    #define CAM_NEED_SET_ZOOM_DELAY             300
    #define MKDIR_RETURN_ONE_ON_SUCCESS         1

    #undef  REMOTE_SYNC_STATUS_LED

    #undef  CAM_AF_LED
    #define CAM_AF_LED                          1

    #define CAM_SD_OVER_IN_AF                   1
    #define CAM_SD_OVER_IN_MF                   1

    #define CAM_HAS_CANON_RAW                   1
    #define CAM_HAS_WIFI                        1
