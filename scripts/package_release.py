#!/usr/bin/env python3
"""Package hardware-verified CHDK S120 1.01a SD-card ready ZIP for GitHub Releases.

No copyrighted Canon ROM files are included — only GPL-2.0 CHDK build outputs
(DISKBOOT.BIN, modules/*.flt) and the zh-TW language/font assets.
"""

from __future__ import annotations

import argparse
from pathlib import Path
import zipfile

README_SD = """Canon PowerShot S120 (Firmware 1.01a) — CHDK + Taiwan Traditional Chinese UI
============================================================================

This archive contains pre-built, hardware-verified CHDK binaries for the
Canon PowerShot S120 (firmware 1.01a, DIGIC 6 / DryOS R52). No Canon ROM
files are included; everything loads into RAM from the SD card and never
modifies internal camera flash.

Quick SD Card Setup
-------------------
1. Use a spare FAT32-formatted SD card (<= 32 GB recommended).
2. Write the "BOOTDISK" signature at bootsector offset 0x1E0 on the SD card
   (e.g., via STICK / EOScard / `scripts/canon-basic/script_disk_tool.py`).
3. Extract the contents of this ZIP to the ROOT of the SD card so you have:
     /DISKBOOT.BIN
     /CHDK/MODULES/*.flt
     /CHDK/SCRIPTS/*.lua  (includes s120_tl.lua, interval.lua, motion.lua, hdr.lua)
     /CHDK/GRIDS/*.grd    (composition grids: Rule of Thirds, Golden Ratio, 16:9, etc.)
     /CHDK/LANG/zh_tw.lng
     /CHDK/FONTS/zh_tw16.cjk
4. Slide the SD card's physical write-protect switch to LOCK.
   (CHDK bypasses read-only mode in software so photos & DNGs save normally.)
5. Insert the SD card and power on the camera.

Switch Menu to Taiwan Traditional Chinese (繁體中文)
---------------------------------------------------
1. Press the <ALT> button (`RING FUNC.` by default on S120).
2. Press MENU -> CHDK Settings -> Menu Settings -> Language...
3. Select `ZH_TW.LNG`. (`zh_tw16.cjk` lazy-loads automatically.)

快速安裝說明（臺灣繁體中文）
----------------------------
1. 準備一張備用 FAT32 格式 SD 卡（建議 32 GB 以下）。
2. 在 SD 卡開機磁區位移 0x1E0 寫入 `BOOTDISK` 標記（可使用專案內的
   `scripts/canon-basic/script_disk_tool.py` 或 STICK / EOScard）。
3. 將本壓縮檔解壓縮到 SD 卡根目錄，確認檔案結構為：
     /DISKBOOT.BIN
     /CHDK/MODULES/*.flt
     /CHDK/SCRIPTS/*.lua  （含 s120_tl.lua 縮時星空腳本、interval/motion/hdr）
     /CHDK/GRIDS/*.grd    （構圖網格：三分法、黃金比例、16:9 等）
     /CHDK/LANG/zh_tw.lng
     /CHDK/FONTS/zh_tw16.cjk
4. 將 SD 卡側邊的實體防寫開關撥至 LOCK（CHDK 會於軟體層忽略唯讀狀態，
   可正常拍照與寫入 DNG）。
5. 插入 SD 卡開機進入 CHDK 後，依序操作：
   <ALT>（預設為 RING FUNC. 鍵）-> MENU -> CHDK Settings -> Menu Settings -> Language... -> 選擇 ZH_TW.LNG
   （zh_tw16.cjk 會自動懶載入，無須另外指定字型。）

License: GNU GPL v2.0 (source & build instructions in repository).
"""


def main() -> int:
    parser = argparse.ArgumentParser(description="Package SD-card ready CHDK ZIP for S120 1.01a")
    parser.add_argument(
        "-o",
        "--output",
        default=None,
        help="Output zip path (default: dist/s120-101a-chdk-zh_tw.zip)",
    )
    args = parser.parse_args()

    repo_root = Path(__file__).resolve().parent.parent
    chdk_dir = repo_root / "chdk"
    diskboot = chdk_dir / "bin" / "DISKBOOT.BIN"
    modules_dir = chdk_dir / "CHDK" / "MODULES"
    scripts_dir = chdk_dir / "CHDK" / "SCRIPTS"
    custom_scripts_dir = repo_root / "scripts" / "lua"
    grids_dir = chdk_dir / "CHDK" / "GRIDS"
    lng_file = repo_root / "scripts" / "zh-tw" / "zh_tw.lng"
    font_file = repo_root / "scripts" / "zh-tw" / "zh_tw16.cjk"

    for required in (diskboot, lng_file, font_file):
        if not required.is_file():
            raise SystemExit(f"Missing required file: {required}. Run scripts/build.sh first.")

    flt_files = sorted(modules_dir.glob("*.flt"))
    if not flt_files:
        raise SystemExit(f"No .flt modules found in {modules_dir}. Run scripts/build.sh first.")

    lua_files: dict[str, Path] = {}
    if scripts_dir.is_dir():
        for lua in sorted(scripts_dir.glob("*.lua")):
            lua_files[lua.name] = lua
    if custom_scripts_dir.is_dir():
        for lua in sorted(custom_scripts_dir.glob("*.lua")):
            lua_files[lua.name] = lua

    grd_files = sorted(grids_dir.glob("*.grd")) if grids_dir.is_dir() else []

    out_path = Path(args.output) if args.output else repo_root / "dist" / "s120-101a-chdk-zh_tw.zip"
    out_path.parent.mkdir(parents=True, exist_ok=True)

    with zipfile.ZipFile(out_path, "w", compression=zipfile.ZIP_DEFLATED, compresslevel=9) as zf:
        zf.write(diskboot, "DISKBOOT.BIN")
        for flt in flt_files:
            zf.write(flt, f"CHDK/MODULES/{flt.name}")
        for name, lua in sorted(lua_files.items()):
            zf.write(lua, f"CHDK/SCRIPTS/{name}")
        for grd in grd_files:
            zf.write(grd, f"CHDK/GRIDS/{grd.name}")
        zf.write(lng_file, "CHDK/LANG/zh_tw.lng")
        zf.write(font_file, "CHDK/FONTS/zh_tw16.cjk")
        zf.writestr("README_SD_INSTALL.txt", README_SD)

    size_kb = out_path.stat().st_size / 1024.0
    print(
        f"[ok] Packaged {out_path} ({size_kb:.1f} KiB, "
        f"{len(flt_files)} modules, {len(lua_files)} scripts, {len(grd_files)} grids)"
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
