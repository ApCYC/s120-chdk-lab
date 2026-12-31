// !!! THIS FILE IS GENERATED. DO NOT EDIT. !!!
#include "stubs_asm.h"

// Camera info:
//   Main firmware start: 0xfc020000
//   DRYOS R52 (DRYOS version 2.3, release #0052) @ 0xfc544120 ref @ 0xfc04c374
//   Firmware Ver GM1.01A   // Found @ 0xfc14fc40, "GM1.01A" @ 0xfc14fc4d

// Values for makefile.inc
//   PLATFORMOSVER = 52
//   DIGIC = 60
//   MEMISOSTART = 0x30ba30
//   MEMBASEADDR = 0x8000
//   ARAM_HEAP_START = 0x006ce000#  Found @0xfc42f294
//   ARAM_HEAP_SIZE = 0x00022000#  Found @0xfc42f26e

// Detected address ranges:
// ROM      0xfc000000 - 0xfe000000 (33554432 bytes)
// RAM code 0x010c1000 - 0x010df4e0 copied from 0xfcc285cc ( 124128 bytes)
// RAM data 0x00008000 - 0x000333e4 copied from 0xfcbfd1e8 ( 177124 bytes)
// EVEC     0x00000000 - 0x00000038 copied from 0xfc063380 (     56 bytes)

// Zico Xtensa blobs:
// zico_0 0xbff20000 - 0xbff27300 copied from 0xfc9fc7b0 (  29440 bytes)
// zico_1 0xbff00000 - 0xbff04780 copied from 0xfca03ab8 (  18304 bytes)
// zico_2 0x80a00000 - 0x80afc208 copied from 0xfca08240 (1032712 bytes)

// Omar ARM blobs:
// omar_0 0xdff00000 - 0xdff01658 copied from 0xfc544348 (   5720 bytes)
// omar_1 0x40700000 - 0x40750c78 copied from 0xfc5459a0 ( 330872 bytes)

// Found DryOS versions:
// 0xfc544120 main  "DRYOS version 2.3, release #0052"
// 0xfc55c150 other "DRYOS version 2.3, release #0052"
// 0xfca0b8c0 other "DRYOS version 2.3, release #0052"

// Values below go in 'platform_camera.h':
//#define CAM_DRYOS         1
//#define CAM_DRYOS_2_3_R39 1 // Defined for cameras with DryOS version R39 or higher
//#define CAM_DRYOS_2_3_R47 1 // Defined for cameras with DryOS version R47 or higher
//#define CAM_HAS_WIFI 1 // Firmware has wifi support (only define if camera has hardware)
//#undef  CAM_UNCACHED_BIT
//#define CAM_UNCACHED_BIT  0x40000000 // Found @0xfc169cb8
//#define CAM_HAS_ND_FILTER 1 // Camera has ND filter
// Camera has an iris (CAM_HAS_IRIS_DIAPHRAGM default)

// physw_event_table 0xfc597084 Found @0xfc0773d8
// Values below go in 'platform_kbd.h':
//#define SD_READONLY_FLAG    0x20000000 // Found @0xfc597134, levent 0x20a
//#define SD_READONLY_IDX     1
//#define USB_MASK            0x10000000 // Found @0xfc597164, levent 0x202
//#define USB_IDX             2
//#define BATTCOVER_FLAG      0x00000200 // Found @0xfc597144, levent 0x205
//#define BATTCOVER_IDX       2
//#define ANALOG_AV_FLAG      0x00008000 // Found @0xfc59711c, levent 0x200 (non-inverted logic)
//#define ANALOG_AV_IDX       1

// Keymap values for kbd.c. Additional keys may be present, only common values included here.
// WARNING: Key name / function may vary! Values for unknown DryOS versions should not be trusted!
//KeyMap keymap[] = {
//    { 0, KEY_ZOOM_OUT        ,0x00000002 }, // Found @0xfc597084, levent 0x04
//    { 0, KEY_ZOOM_IN         ,0x00000004 }, // Found @0xfc59708c, levent 0x03
//    { 0, KEY_VIDEO           ,0x00000008 }, // Found @0xfc597094, levent 0x02
//    { 0, KEY_MENU            ,0x00000010 }, // Found @0xfc59709c, levent 0x0b
//    { 0, KEY_UP              ,0x00000020 }, // Found @0xfc5970a4, levent 0x06
//    { 0, KEY_DOWN            ,0x00000040 }, // Found @0xfc5970ac, levent 0x07
//    { 0, KEY_RIGHT           ,0x00000080 }, // Found @0xfc5970b4, levent 0x09
//    { 0, KEY_LEFT            ,0x00000100 }, // Found @0xfc5970bc, levent 0x08
//    { 0, KEY_SET             ,0x00000200 }, // Found @0xfc5970c4, levent 0x0a
//    { 0, KEY_PLAYBACK        ,0x00010000 }, // Found @0xfc5970d4, levent 0x101
//    { 0, KEY_POWER           ,0x00020000 }, // Found @0xfc5970dc, levent 0x100
//    { 0, KEY_SHOOT_FULL      ,0x000c0000 }, // Found @0xfc5970ec, levent 0x01
//    { 0, KEY_SHOOT_FULL_ONLY ,0x00080000 }, // Found @0xfc5970ec, levent 0x01
//    { 0, KEY_SHOOT_HALF      ,0x00040000 }, // Found @0xfc5970e4, levent 0x00
//    { 0, 0, 0 }
//};

// canon_mode_list 0xfc82e048 Found @0xfc0a1844
// Check modemap values from 'platform/CAMERA/shooting.c':
// 32769  0x8001 In firmware but not in current modemap
// 32771  0x8003 In firmware but not in current modemap
// 32770  0x8002 In firmware but not in current modemap
// 32772  0x8004 In firmware but not in current modemap
//  8754  0x2232 In firmware but not in current modemap
//  8753  0x2231 In firmware but not in current modemap
//  8757  0x2235 In firmware but not in current modemap
//  8759  0x2237 In firmware but not in current modemap
//  8758  0x2236 In firmware but not in current modemap
// 32830  0x803e In firmware but not in current modemap
// 16447  0x403f In firmware but not in current modemap
// 16448  0x4040 In firmware but not in current modemap
// 16465  0x4051 In firmware but not in current modemap
//  8761  0x2239 In firmware but not in current modemap
// 16403  0x4013 In firmware but not in current modemap
// 32777  0x8009 In firmware but not in current modemap
//  8748  0x222c In firmware but not in current modemap
// 16411  0x401b In firmware but not in current modemap
// 16414  0x401e In firmware but not in current modemap
//  8747  0x222b In firmware but not in current modemap
//  8749  0x222d In firmware but not in current modemap
// 33296  0x8210 In firmware but not in current modemap
// 32768  0x8000 In firmware but not in current modemap
// 33295  0x820f In firmware but not in current modemap
// 33332  0x8234 In firmware but not in current modemap
//  8769  0x2241 In firmware but not in current modemap
// 16947  0x4233 In firmware but not in current modemap
// 16413  0x401d In firmware but not in current modemap
// 16942  0x422e In firmware but not in current modemap
// 16943  0x422f In firmware but not in current modemap
// 16944  0x4230 In firmware but not in current modemap
//  2633  0x0a49 In firmware but not in current modemap
//  2638  0x0a4e In firmware but not in current modemap
//  4162  0x1042 In firmware but not in current modemap

// Known propcases
// //      PROPCASE_AFSTEP 13
// #define PROPCASE_FOCUS_STATE 18
// #define PROPCASE_AV 23
// #define PROPCASE_BV 34
// //      PROPCASE_DELTA_DIGITALGAIN 77
// #define PROPCASE_DELTA_SV 79
// //      PROPCASE_DELTA_ND 80
// //      PROPCASE_FELOCK 114
// #define PROPCASE_FLASH_ADJUST_MODE 121
// #define PROPCASE_FLASH_FIRE 122
// //      PROPCASE_HSCAPTURE 138
// #define PROPCASE_EV_CORRECTION_2 210
// #define PROPCASE_ORIENTATION_SENSOR 222
// #define PROPCASE_SV_MARKET 249
// //      PROPCASE_SVFIX 250
// #define PROPCASE_TV 265
// Guessed propset: 6

// EXMEM types:
// EXMEM_RAMDISK        0
// EXMEM_COM            1
// EXMEM_FORMATTER      2
// EXMEM_SHADING        3
// EXMEM_FAMODE         4
// EXMEM_FIRMUP         5
// EXMEM_FIRMUP_VRAM    6
// EXMEM_FIRMUP_INFLATE 7
// EXMEM_DVLPWORK       8
// EXMEM_EVF            9
// EXMEM_SCRIPT         10
// EXMEM_GPS            11
// EXMEM_FACEAUTH       12
// EXMEM_OHYEARLOG      13
// EXMEM_WIFI           14
// EXMEM_MULTI_PLY      15
// EXMEM_FEP            16
// EXMEM_FILESTORE      17
// EXMEM_MOVIE_REC      18
// EXMEM_MOVIE_PLY      19
// EXMEM_WIFI_RESIZE    20
// EXMEM_PCEVF          21
// EXMEM_WIDE           22
// EXMEM_NARROW         23
// EXMEM_AUTO_GIS_MODE  24
// EXMEM_NP_GIS_MODE    25
// EXMEM_TRIPODHDR_MODE 26
// EXMEM_HSHQ_MODE      27
// EXMEM_CRAW_REC       28
// EXMEM_BACKBLUR       29
// EXMEM_ASTRO          30

// Values below can be overridden in 'stubs_min.S':
DEF(ctypes                            ,0xfc5441c8) // Found @0xfc03da78
DEF(physw_run                         ,0x00008328) // Found @0xfc074cee
DEF(physw_sleep_delay                 ,0x00008330) // (0x8328+0x8) Found @0xfc074cf2
DEF(physw_status                      ,0x00034c5c) // Found @0xfc074fdc
DEF(fileio_semaphore                  ,0x00012588) // Found @0xfc071326
// levent_table not found
DEF(FlashParamsTable                  ,0xfc82e2e0) // Found @0xfc0a1858
DEF(playrec_mode                      ,0x0000be1c) // (0xbe18+0x4) Found @0xfc2be5d6
DEF(jpeg_count_str                    ,0x000edb8c) // Found @0xfc21c422
DEF(zoom_busy                         ,0x00012998) // (0x12978+0x20) Found @0xfc1c6286
DEF(focus_busy                        ,0x0001276c) // (0x12764+0x8) Found @0xfc2fbdba
DEF(imager_active                     ,0x000086a0) // (0x869c+0x4) Found @0xfc0d5eca
DEF(canon_menu_active                 ,0x0000c8ec) // (0xc8e4+0x8) Found @0xfc2d8e02
DEF(file_counter_var                  ,0x000124b4) // Found @0xfc1bcb3c
DEF(cameracon_state                   ,0x00008978) // (0x8968+0x10) Found @0xfc0c1e02
DEF(_nrflag                           ,0x0001c380) // (0x1c374+0xc) Found @0xfc34899c
DEF(av_override_semaphore             ,0x0002354c) // Found @0xfc50b6e0
DEF(active_bitmap_buffer              ,0x0000c8b8) // (0xc884+0x34) Found @0xfc151d04
DEF(displaytype                       ,0x00008fd8) // (0x8fc0+0x18) Found @0xfc13a486
DEF(bitmap_buffer                     ,0x0000c8bc) // (0xc884+0x38) Found @0xfc151d0a
DEF(palette_control                   ,0x00013b2c) // Found @0xfc30e8f8
DEF(palette_buffer_ptr                ,0x00013b48) // (0x13b2c+0x1c) Found @0xfc30e916
DEF(active_palette_buffer             ,0x00013b3c) // (0x13b2c+0x10) Found @0xfc30e8fe
DEF(live_free_cluster_count           ,0x000f57d0) // (0xf5798+0x38) Found @0xfc067964
DEF_CONST(uiprop_count                      ,0x00000094) // Found @0xfc08d824
DEF(exmem_alloc_table                 ,0x0003c350) // Found @0xfc0778c6
DEF(exmem_types_table                 ,0xfcc010d4) // Found @0xfc0778ca
DEF_CONST(exmem_type_count                  ,0x0000001f) // Found @0xfcc010d4
DEF(debug_logging_ptr                 ,0x0001c184) // Found @0xfc34359a
DEF(debug_logging_flag                ,0x0001c17c) // Found @0xfc343594
DEF(mzrm_sendmsg_ret_adr              ,0xfc2b39af)
DEF_CONST(fw_yuv_layer_buf                  ,0x41815800) // Found @0xfc1a9420

NHSTUB(AllocateUncacheableMemory              ,0xfc169c89) //  0
NHSTUB(Close                                  ,0xfc31ac61) //  0
NHSTUB(CreateBinarySemaphore                  ,0x010c5965) //  0
NHSTUB(CreateTask                             ,0x010c5239) //  0
NHSTUB(DebugAssert                            ,0x010c5c8d) //  0
NHSTUB(DeleteDirectory_Fut                    ,0xfc2ebc81) //  0
NHSTUB(DeleteFile_Fut                         ,0xfc2ebc37) //  0
NHSTUB(DeleteSemaphore                        ,0x010c59df) //  0
NHSTUB(DoAELock                               ,0xfc259f15) //  0
NHSTUB(DoAFLock                               ,0xfc259c87) //  0
NHSTUB(EnterToCompensationEVF                 ,0xfc259e8b) //  0
NHSTUB2(ExecuteEventProcedure                  ,0xfc316169) //  0
NHSTUB(ExitFromCompensationEVF                ,0xfc259ec7) //  0
NHSTUB(ExitTask                               ,0x010c539b) //  0
NHSTUB(ExpCtrlTool_StartContiAE               ,0xfc24e4e1) //  0
NHSTUB(ExpCtrlTool_StopContiAE                ,0xfc24e5c1) //  0
NHSTUB(Fclose_Fut                             ,0xfc2ebce3) //  0
NHSTUB(Feof_Fut                               ,0xfc2ebe25) //  0
NHSTUB(Fflush_Fut                             ,0xfc2ebe4d) //  0
NHSTUB(Fgets_Fut                              ,0xfc2ebdc1) //  0
NHSTUB(Fopen_Fut                              ,0xfc2ebcbb) //  0
NHSTUB(Fread_Fut                              ,0xfc2ebd55) //  0
NHSTUB(FreeUncacheableMemory                  ,0xfc169cb5) //  0
NHSTUB(Fseek_Fut                              ,0xfc2ebdf3) //  0
NHSTUB(Fwrite_Fut                             ,0xfc2ebd8b) //  0
NHSTUB(GetBatteryTemperature                  ,0xfc13c9cd) //  0
NHSTUB(GetCCDTemperature                      ,0xfc13c971) //  0
NHSTUB(GetCurrentAvValue                      ,0xfc140f91) //  0
NHSTUB(GetCurrentShutterSpeed                 ,0xfc31b447) //  0
NHSTUB(GetUsableMaxAv                         ,0xfc42bcff) //  0
NHSTUB(GetUsableMinAv                         ,0xfc42bced) //  0
NHSTUB(get_nd_value                           ,0xfc4589a9) //  0
NHSTUB(get_current_nd_value                   ,0xfc458985) //  0
NHSTUB(get_current_deltasv                    ,0xfc16a35f) //  0
NHSTUB(GetCurrentDriveBaseSvValue             ,0xfc16e2ab) //  0
NHSTUB(GetDrive_ClusterSize                   ,0xfc31a229) //  0
NHSTUB(GetDrive_TotalClusters                 ,0xfc31a735) //  0
NHSTUB(GetFocusLensSubjectDistance            ,0xfc2fc9a7) //  0
NHSTUB(GetFocusLensSubjectDistanceFromLens    ,0xfc2fcca1) //  0
NHSTUB(GetKbdState                            ,0xfc073f87) //  0
NHSTUB(GetMemInfo                             ,0xfc540015) //  0
NHSTUB(GetOpticalTemperature                  ,0xfc13ca27) //  0
NHSTUB(GetParameterData                       ,0xfc08e139) //  0
NHSTUB(GetPropertyCase                        ,0xfc30e2cf) //  0
NHSTUB(GetSystemTime                          ,0xfc50d2e1) //  0
NHSTUB(GetVRAMHPixelsSize                     ,0xfc1363ed) //  0
NHSTUB(GetVRAMVPixelsSize                     ,0xfc1363f5) //  0
NHSTUB(GetZoomLensCurrentPoint                ,0xfc1c64d9) //  0
NHSTUB(GetZoomLensCurrentPosition             ,0xfc382a45) //  0
NHSTUB(GiveSemaphore                          ,0x010c5abd) //  0
NHSTUB(IsStrobeChargeCompleted                ,0xfc0e9b4b) //  0
NHSTUB(LEDDrive                               ,0xfc4ff9f1) //  0
NHSTUB(LocalTime                              ,0x010c6289) //  0
// ERROR: LockMainPower is not found.                      //--- ---
NHSTUB(MakeDirectory_Fut                      ,0xfc31af4b) //  0
NHSTUB(MoveFocusLensToDistance                ,0xfc50f5cb) //  0
NHSTUB(MoveIrisWithAv                         ,0xfc50b6cd) //  0
NHSTUB(MoveZoomLensWithPoint                  ,0xfc50bf5b) //  0
NHSTUB(Open                                   ,0xfc31abdd) //  0
NHSTUB(PB2Rec                                 ,0xfc0c0e05) //  0
NHSTUB(PT_MoveDigitalZoomToWide               ,0xfc259699) //  0
NHSTUB(PT_MoveOpticalZoomAt                   ,0xfc5008b9) //  0
NHSTUB(MoveOpticalZoomAt                      ,0xfc259599) //  0
NHSTUB(PT_PlaySound                           ,0xfc15730d) //  0
// ERROR: PostLogicalEventForNotPowerType is not found.    //--- ---
// ERROR: PostLogicalEventToUI is not found.               //--- ---
NHSTUB(PutInNdFilter                          ,0xfc50f24d) //  0
NHSTUB(PutOutNdFilter                         ,0xfc50f273) //  0
NHSTUB(Read                                   ,0xfc12fe2d) //  0
NHSTUB(ReadFastDir                            ,0xfc123259) //  0
NHSTUB(Rec2PB                                 ,0xfc0c0e37) //  0
// ERROR: RenameFile_Fut is not found.                     //--- ---
// ERROR: Restart is not found.                            //--- ---
NHSTUB(ScreenLock                             ,0xfc151c53) //  0
NHSTUB(ScreenUnlock                           ,0xfc151c91) //  0
NHSTUB(SetAE_ShutterSpeed                     ,0xfc511505) //  0
// ERROR: SetAutoShutdownTime is not found.                //--- ---
NHSTUB(SetCurrentCaptureModeType              ,0xfc2ef5b9) //  0
NHSTUB(SetDate                                ,0xfc512959) //  0
// ERROR: SetFileAttributes is not found.                  //--- ---
// ERROR: SetFileTimeStamp is not found.                   //--- ---
NHSTUB(SetLogicalEventActive                  ,0xfc306c3f) //  0
// ERROR: SetParameterData is not found.                   //--- ---
NHSTUB(SetPropertyCase                        ,0xfc30e1b9) //  0
NHSTUB(SetScriptMode                          ,0xfc306c77) //  0
NHSTUB(SleepTask                              ,0x010c51b5) //  0
NHSTUB(TakeSemaphore                          ,0x010c5a49) //  0
NHSTUB(TurnOffBackLight                       ,0xfc13aceb) //  0
NHSTUB(TurnOnBackLight                        ,0xfc13ac8f) //  0
NHSTUB(TurnOnDisplay                          ,0xfc0f9585) //  0
NHSTUB(TurnOffDisplay                         ,0xfc0f9597) //  0
NHSTUB(UnlockAE                               ,0xfc259f33) //  0
NHSTUB(UnlockAF                               ,0xfc259cb7) //  0
// ERROR: UnlockMainPower is not found.                    //--- ---
NHSTUB(VbattGet                               ,0xfc130821) //  0
NHSTUB(Write                                  ,0xfc31ac99) //  0
NHSTUB(WriteSDCard                            ,0xfc1c264b) //  0
NHSTUB(_log                                   ,0x010dac48) //  0
NHSTUB(_log10                                 ,0x010db168) //  0
NHSTUB(_pow                                   ,0x010db2d0) //  0
NHSTUB(_sqrt                                  ,0x010dd350) //  0
NHSTUB(add_ptp_handler                        ,0xfc0f1707) //  0
NHSTUB(apex2us                                ,0xfc0cceb3) //  0
NHSTUB(close                                  ,0xfc12fd27) //  0
NHSTUB(displaybusyonscreen                    ,0xfc159907) //  0
NHSTUB(err_init_task                          ,0xfc0634f1) //  0
NHSTUB(exmem_alloc                            ,0xfc077d95) //  0
NHSTUB(exmem_ualloc                           ,0xfc077b67) //  0
NHSTUB(exmem_ufree                            ,0xfc077d4b) //  0
NHSTUB(free                                   ,0xfc31ef93) //  0
NHSTUB(kbd_p1_f                               ,0xfc074fd5) //  0
NHSTUB(kbd_p1_f_cont                          ,0xfc074fdd) //  0
NHSTUB(kbd_p2_f                               ,0xfc074ab9) //  0
NHSTUB(kbd_read_keys                          ,0xfc074f9f) //  0
NHSTUB(kbd_read_keys_r2                       ,0xfc0773d5) //  0
NHSTUB(lseek                                  ,0xfc31adbd) //  0
NHSTUB(malloc                                 ,0xfc31ef5d) //  0
NHSTUB(memcmp                                 ,0xfc31f0af) //  0
NHSTUB(memcpy                                 ,0xfc0e5381) //  0
NHSTUB(memset                                 ,0xfc106df5) //  0
NHSTUB(mktime_ext                             ,0xfc159dbd) //  0
NHSTUB(open                                   ,0xfc12fcb7) //  0
NHSTUB(OpenFastDir                            ,0xfc1231b9) //  0
NHSTUB(closedir                               ,0xfc123181) //  0
NHSTUB(get_fstype                             ,0xfc31a1c3) //  0
NHSTUB(qsort                                  ,0xfc3231fd) //  0
NHSTUB(rand                                   ,0xfc106dd7) //  0
// ERROR: reboot_fw_update is not found.                   //--- ---
NHSTUB(set_control_event                      ,0xfc3069b9) //  0
NHSTUB(srand                                  ,0xfc106dd1) //  0
NHSTUB(stat                                   ,0xfc31adf5) //  0
NHSTUB(strcat                                 ,0xfc31ec4d) //  0
NHSTUB(strchr                                 ,0xfc15a241) //  0
NHSTUB(strcmp                                 ,0xfc31ee5d) //  0
NHSTUB(strcpy                                 ,0xfc31ee6d) //  0
NHSTUB(strftime                               ,0xfc159ded) //  0
NHSTUB(strlen                                 ,0xfc31eed1) //  0
NHSTUB(strncmp                                ,0xfc15a217) //  0
NHSTUB(strncpy                                ,0xfc31b8c5) //  0
NHSTUB(strrchr                                ,0xfc15a253) //  0
NHSTUB(strtol                                 ,0xfc0e5373) //  0
NHSTUB(strtolx                                ,0xfc0e5231) //  0
   DEF(task_CaptSeq                           ,0xfc147537) //  0
   DEF(task_DvlpSeqTask                       ,0xfc1cf6cb) //  0
   DEF(task_ExpDrv                            ,0xfc230a1d) //  0
   DEF(task_FileWrite                         ,0xfc068b6f) //  0
   DEF(task_InitFileModules                   ,0xfc0c2345) //  0
   DEF(task_MovieRecord                       ,0xfc144ab5) //  0
   DEF(task_PhySw                             ,0xfc074ced) //  0
   DEF(task_TouchPanel                        ,0xfc25114f) //  0
   DEF(task_TricInitTask                      ,0xfc4a1ebb) //  0
   DEF(hook_CreateTask                        ,0x010c5238) //  0
NHSTUB(time                                   ,0x010c5f41) //  0
NHSTUB(vsprintf                               ,0xfc0c43bb) //  0
NHSTUB(undisplaybusyonscreen                  ,0xfc159a5d) //  0
NHSTUB(EngDrvRead                             ,0xfc31ed25) //  0
NHSTUB(PTM_GetCurrentItem                     ,0xfc314211) //  0
NHSTUB(DisableISDriveError                    ,0xfc50c4f7) //  0
NHSTUB(CancelHPTimer                          ,0x010c5c8d) //  0
// ERROR: SetHPTimerAfterNow is not found.                 //--- ---
NHSTUB(SetEventFlag                           ,0x010c5599) //  0
NHSTUB(transfer_src_overlay                   ,0xfc15136b) //  0
NHSTUB(bzero                                  ,0x010d8494) //  0
NHSTUB(memset32                               ,0x010d8498) //  0
NHSTUB(get_dial_hw_position                   ,0xfc37ff13) //  0
NHSTUB(PT_MFOn                                ,0xfc25aebd) //  0
NHSTUB(PT_MFOff                               ,0xfc25aef1) //  0
NHSTUB(GetAdChValue                           ,0xfc13ba6f) //  0
NHSTUB(SetVideoOutType                        ,0xfc511a95) //  0
NHSTUB(GetVideoOutType                        ,0xfc511a05) //  0
NHSTUB(IsWirelessConnect                      ,0xfc1391e7) //  0
