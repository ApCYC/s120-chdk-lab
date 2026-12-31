// S120 1.01a — manually verified stubs from dumps/PRIMARY_32M.BIN

#include "stubs_asm.h"

// BEWARE: thumb functions NEED the thumb bit set (odd addresses)

#define NULL_SUB 0xfc02109d

NHSTUB(CancelHPTimer                          ,0xfc14f781) // Verified after SetHPTimerAfterTimeout @0xfc14f780
NHSTUB(GetImageFolder                         ,0xfc2e6321) // Verified in CobjMngr.c: calls sub_fc2e61c4 (cmp r3, #0x80) and prepends uppercase drive letter 'A' @ 0xfc2e63ba (0xfc2e6257 lacked drive letter -> DriveLetterManager.c:105 ASSERT)
NHSTUB(LockMainPower                          ,0xfc14fd95) // Exported @0xfc14fe58 (subw r1, pc, #0xbf)
NHSTUB(LogCameraEvent                         ,0xfc2e9ceb) // From funcs_by_name.csv
NHSTUB(MakeSDCardBootable                     ,0xfc31ab43) // Verified @0xfc31ab42 (writes BOOTDISK at 0x40/0x1e0)
NHSTUB(PostLogicalEventForNotPowerType        ,0xfc30ff01) // Exported @0xfc31006e (subw r1, pc, #0x16b)
NHSTUB(PostLogicalEventToUI                   ,0xfc30ff2d) // Exported @0xfc310064 (subw r1, pc, #0x133)
NHSTUB(RenameFile_Fut                         ,0xfc2ebbd5) // Verified right above DeleteFile_Fut @0xfc2ebbd4
NHSTUB(Restart                                ,0xfc0d5c21) // Verified @0xfc0d5c20 (calls StopRedirectUART_FW, sets 0x4ffc=0x12345678, jumps to 0xfc020001)
NHSTUB(SetAutoShutdownTime                    ,0xfc14fde1) // Exported @0xfc14fe4e (subw r1, pc, #0x6b)
NHSTUB(SetFileAttributes                      ,0xfc31aef5) // Verified right after SetFileTimeStamp @0xfc31aef4
NHSTUB(SetFileTimeStamp                       ,0xfc31aead) // Verified @0xfc31aeac (checks 0x12cea600)
NHSTUB(SetHPTimerAfterNow                     ,0xfc14f6e9) // Verified via LcdSequence.c @0xfc0f99c2
NHSTUB(SetParameterData                       ,0xfc08e0c5) // Verified right above GetParameterData @0xfc08e0c4 (cmp r4, #0x9a)
NHSTUB(UnlockMainPower                        ,0xfc14fd35) // Exported @0xfc14fe66 (subw r1, pc, #0x12b)
NHSTUB(reboot_fw_update                       ,0xfc3859e9) // Verified @0xfc3859e8 (FirmUpgrade.c, calls Restart(7))
NHSTUB(SetZoomActuatorSpeedPercent            ,NULL_SUB)   // Not supported on DIGIC 6
