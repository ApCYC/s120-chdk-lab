' Phase 2: ROM Dumper for Canon PowerShot S120 (DIGIC 6 / DryOS R52)
' Dumps 0xFC000000 .. 0xFFFFFFFB (0x03FFFFFC bytes = 67,108,860 bytes / ~64 MiB)
' in four 16 MiB chunks to A/PRIMARY.BIN with live LCD progress and A/CBDUMPER.LOG.
' Purely read-only w.r.t. camera ROM/Flash; only writes files to SD card (A/).

private sub Initialize()
    if System.Create() = -1 then
        SystemEventInit()
    end if

    UI.CreatePublic()
    msg = LCDMsg_Create()
    if msg >= 0 then
        LCDMsg_SetStr(msg, "S120 Dumper: start")
    end if

    logf = Fopen_Fut("A/CBDUMPER.LOG", "wb")
    if logf <> 0 then
        Fwrite_Fut("Start 0xFC000000 ", 17, 1, logf)
        Fclose_Fut(logf)
    end if

    f = Fopen_Fut("A/PRIMARY.BIN", "wb")
    if f <> 0 then
        if msg >= 0 then
            LCDMsg_SetStr(msg, "Dumping 1/4 FC000000")
        end if
        Fwrite_Fut(0xFC000000, 0x01000000, 1, f)

        if msg >= 0 then
            LCDMsg_SetStr(msg, "Dumping 2/4 FD000000")
        end if
        Fwrite_Fut(0xFD000000, 0x01000000, 1, f)

        if msg >= 0 then
            LCDMsg_SetStr(msg, "Dumping 3/4 FE000000")
        end if
        Fwrite_Fut(0xFE000000, 0x01000000, 1, f)

        if msg >= 0 then
            LCDMsg_SetStr(msg, "Dumping 4/4 FF000000")
        end if
        Fwrite_Fut(0xFF000000, 0x00FFFFFC, 1, f)

        Fclose_Fut(f)

        logf = Fopen_Fut("A/CBDUMPER.LOG", "a")
        if logf <> 0 then
            Fwrite_Fut("Done 0x03FFFFFC", 15, 1, logf)
            Fclose_Fut(logf)
        end if

        if msg >= 0 then
            LCDMsg_SetStr(msg, "Dump DONE! PRIMARY.BIN")
        end if
    else
        if msg >= 0 then
            LCDMsg_SetStr(msg, "ERROR: open failed")
        end if
    end if
end sub
