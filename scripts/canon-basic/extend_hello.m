' Phase 1: Canon Basic verification script for Canon PowerShot S120 (DIGIC 6 / DryOS R52)
' Safe test: writes A/CB_TEST.TXT to the SD card and attempts an on-screen LCD message.
' Does NOT write to Flash ROM or calibration memory.

private sub Initialize()
    if System.Create() = -1 then
        SystemEventInit()
    end if

    f = Fopen_Fut("A/CB_TEST.TXT", "wb")
    if f <> 0 then
        Fwrite_Fut("S120 Canon Basic OK", 19, 1, f)
        Fclose_Fut(f)
    end if

    UI.CreatePublic()
    a = LCDMsg_Create()
    if a >= 0 then
        LCDMsg_SetStr(a, "S120 Canon Basic OK")
    end if
end sub
