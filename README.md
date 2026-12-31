---
title: s120-chdk-lab
created: 2026-12-30
tags:
  - canon
  - powershot-s120
  - canon-basic
  - chdk
  - digic6
  - dryos
---

# `s120-chdk-lab`

[![English](https://img.shields.io/badge/Language-English-blue.svg)](README.md)
[![繁體中文（臺灣）](https://img.shields.io/badge/Language-繁體中文（臺灣）-lightgrey.svg)](README.zh-TW.md)

[![License: GPL v2](https://img.shields.io/badge/License-GPL_v2-green.svg)](LICENSE)
![Canon S120](https://img.shields.io/badge/Canon%20S120-1.01a%20%28DIGIC%206%29-red.svg)
![CHDK Port](https://img.shields.io/badge/CHDK%20Port-Hardware%20Verified-brightgreen.svg)

A non-destructive SD-card hacking and **CHDK (Canon Hack Development Kit)** porting lab for the **Canon PowerShot S120 (`1.01a`, DIGIC 6 / DryOS R52)** — progressing from Canon Basic (`extend.m`) scripting and full ROM dumping to a hardware-verified CHDK port with shooting/filewrite/DNG hooks and a custom **Taiwan Traditional Chinese UTF-8 CJK bitmap UI**.

> Everything loads into camera RAM from the SD card. **No firmware flashing, no hardware teardown** — unlock or remove the SD card and reboot to return to 100% stock Canon firmware.

## Target Camera

| Field | Value |
| --- | --- |
| Model | Canon PowerShot S120 |
| CanonModelID / P-ID | `0x3550000` / `0x3275` (`12917`) |
| Firmware Version | `1.01a` (`GM1.01A`, EXIF `0x1010100`, built `Sep 13 2013`) |
| Platform / OS | DIGIC 6 / DryOS R52 (`DRYOS version 2.3, release #0052`, ARM Cortex-R4 / Thumb-2) |
| Flash ROM | 32 MiB (`0xFC000000..0xFDFFFFFF`, mirrored at `0xFE000000..0xFFFFFFFF`) |
| `DISKBOOT.BIN` Encoding | Dancingbits v11 |
| Reference Sibling Port | `g16` (`1.01a`), `sx280hs` |

## Current Status

All core milestones are **hardware-verified on S120 `1.01a`**. See the full checklist in [Roadmap](docs/roadmap.md):

1. **Phase 1 — Canon Basic Boot (`extend.m`) [Complete]**
   - Prepared a FAT32 SD card with the `SCRIPT` bootsector marker at offset `0x1F0`.
   - Verified read-only `script.req` + `extend.m` execution in Playback mode.
2. **Phase 2 — `1.01a` ROM Dump & Reverse Engineering [Complete]**
   - Dumped the mirrored 64 MiB space (`67,108,860` bytes) and verified byte-for-byte mirror identity down to the 32 MiB physical ROM ([ROM dump log](notes/phase2-rom-dump-101a.md)).
   - Ran `finsig_thumb2` and `capdis` against `g16` to map DryOS R52 stubs, memory regions, keys, and LED GPIO (`0xD20B0994`) ([Analysis & G16 comparison](notes/phase2-finsig-and-g16-comparison.md)).
3. **Phase 3A — Bootable CHDK Framework [Complete]**
   - Verified LED blinker via `BOOTDISK` (`0x1E0`) + SD write-protect lock switch.
   - Built `loader/s120` and minimal `platform/s120` (`boot.c`, `kbd.c`, `lib.c`) booting into the CHDK splash screen and menu.
4. **Phase 3B — Hardware Stability Fixes [Complete]**
   - Fixed intermittent **Memory card error** (`SdPowerOff`: `sub_fc0acbaa` → `sub_fc0acae6` in `boot.c`).
   - Fixed shutdown on exiting `<ALT>` after scrolling dials (`ASSERT!! RotaryEncoder_Camif.c Line 523`; `dial_positions`: `0x0000fcd0` → `0x0000fce0` in `stubs_min.S`).
   - Verified `VbattGet` (`0xfc130821` → `0xfc1305f4`) returns direct mV matching NB-6LH (`3400..4150 mV`), UI persistence, and zero new `ROMLOG.LOG` crashes ([Stage 3B notes](notes/phase3b-stability-fixes.md)).
5. **Phase 3C — Core Shooting, Filewrite, CRC & DNG [Complete]**
   - Implemented `capt_seq.c` (`task_CaptSeq`, `task_ExpDrv`, `nrflag`), `filewrite.c` (`task_FileWrite`), verified RAW buffers (`active_raw_buffer`, `raw_buffers`, `raw_buffers_jpeg`), and 4 genuine ROM CRC32 blocks (`firmware_crc_data.h`).
   - Enabled `CAM_DATE_FOLDER_NAMING = 0x80` using `GetImageFolder = 0xfc2e6321` (with `'A'` drive letter prefix, resolving `ASSERT!! DriveLetterManager.c Line 105`).
   - Hardware-verified **19.29 MB `.DNG`** capture directly into Canon's date folder (`DCIM/100___12/`).
6. **Taiwan Traditional Chinese UTF-8 CJK UI [Complete]**
   - Extended CHDK's 8-bit `rbf_font.c`, `gui_draw_text.c`, `gui_mbox.c`, and `gui.c` with a lightweight lazy-loaded 1bpp CJK bitmap engine (`cjk_utf8_decode_next`, `cjk_utf8_line_cols`, `draw_utf8_padded`) while keeping 100% backward compatibility with legacy 8-bit `.lng` files.
   - Added complete Taiwan Traditional Chinese photography translation `scripts/zh-tw/zh_tw.lng` (672 IDs) and compact `SourceHanSansTW` 16×16 1bpp font `scripts/zh-tw/zh_tw16.cjk` (531 glyphs, `18,066` bytes).

## Repository Layout

```text
s120-chdk-lab/
├── README.md                 # English overview & build guide
├── README.zh-TW.md           # Taiwan Traditional Chinese overview
├── docs/
│   └── roadmap.md            # Phase-by-phase checklist
├── port/
│   ├── loader/s120/          # CHDK loader for S120 1.01a
│   └── platform/s120/        # CHDK platform port (boot, kbd, shooting, capt_seq, filewrite, CRC)
├── scripts/
│   ├── blinker/              # Standalone LED GPIO blinker test (0xD20B0994)
│   ├── canon-basic/          # Canon Basic scripts (script.req, extend*.m, script_disk_tool.py)
│   └── zh-tw/                # zh_tw.lng, zh_tw16.cjk, build_cjk_font.py, rbf_font_utf8.patch
├── notes/                    # Dump logs, finsig/G16 comparison, and Stage 3B debugging notes
└── dumps/                    # Local ROM dump directory (*.BIN ignored by .gitignore)
```

## Build from Source

Prerequisites: `git`, `make`, `python3`, host `gcc`/`g++`, and `arm-none-eabi-gcc` / `arm-none-eabi-binutils` / `arm-none-eabi-newlib`.

```bash
# 1. Clone this repository and official CHDK trunk inside it (ignored by .gitignore)
cd /path/to/s120-chdk-lab
git clone https://github.com/CHDK/chdk.git chdk

# 2. Copy the S120 1.01a port into chdk/
cp -r port/loader/s120 chdk/loader/s120
cp -r port/platform/s120 chdk/platform/s120

# 3. Apply the UTF-8 CJK UI patch and copy language/font assets
git -C chdk apply ../scripts/zh-tw/rbf_font_utf8.patch
mkdir -p chdk/CHDK/LANG chdk/CHDK/FONTS
cp scripts/zh-tw/zh_tw.lng chdk/CHDK/LANG/zh_tw.lng
cp scripts/zh-tw/zh_tw16.cjk chdk/CHDK/FONTS/zh_tw16.cjk

# 4. Build (DO NOT use -j; CHDK's Makefiles have parallel race conditions)
make -C chdk PLATFORM=s120 PLATFORMSUB=101a clean
make -C chdk PLATFORM=s120 PLATFORMSUB=101a fir
```

> **Build Notes (GCC 16 & Parallel Make)**
> - Always run single-threaded (`make` without `-j`) to avoid missing generated headers or link races in `chdk/`.
> - With newer toolchains (e.g., GCC 16), CHDK host/ARM build rules may require relaxing new default warnings/C standard flags if upstream `arm_rules.inc` / `makefile_modules.inc` have not yet been updated for GCC 16.
> - If you modify `scripts/zh-tw/zh_tw.lng`, regenerate `zh_tw16.cjk` with `python3 scripts/zh-tw/build_cjk_font.py` and keep both copies in sync.

## SD Card Setup & Switching to `ZH_TW.LNG`

1. Use a spare **FAT32 SD card** (≤ 32 GB recommended) and write the `BOOTDISK` signature at offset `0x1E0` (you can inspect/prepare boot flags with `scripts/canon-basic/script_disk_tool.py`).
2. Copy the build artifacts to the SD card (replace `/run/media/$USER/CANON_DC` with your mount point):

```bash
SD="/run/media/$USER/CANON_DC"
cp chdk/bin/DISKBOOT.BIN "$SD/"
mkdir -p "$SD/CHDK/MODULES" "$SD/CHDK/LANG" "$SD/CHDK/FONTS"
cp chdk/CHDK/MODULES/*.flt "$SD/CHDK/MODULES/"
cp chdk/CHDK/LANG/zh_tw.lng "$SD/CHDK/LANG/"
cp chdk/CHDK/FONTS/zh_tw16.cjk "$SD/CHDK/FONTS/"
sync
```

3. Slide the SD card's physical **write-protect switch to LOCK** (CHDK bypasses read-only mode in software so photos and DNGs still save normally).
4. Power on the camera. To switch the menu to Taiwan Traditional Chinese:
   `<ALT>` → `MENU` → `CHDK Settings` → `Menu Settings` → `Language...` → select **`ZH_TW.LNG`**.
   (`zh_tw16.cjk` is lazy-loaded automatically — no manual font selection required.)

## Safety & Legal Disclaimer

- **Non-destructive only**: Code runs exclusively in volatile RAM from the SD card. Never call unknown flash-writing Event Procedures.
- **No copyrighted firmware included**: Original Canon ROM dumps (`dumps/*.BIN`) are excluded by `.gitignore` and are **not** distributed in this repository.
- **Use at your own risk**: Always use a spare SD card and a charged battery. If the camera ever freezes, remove and reinsert the battery to recover.

## License

This project (including the S120 CHDK port under `port/` and the CHDK UTF-8 CJK UI patch under `scripts/zh-tw/`) is licensed under the **GNU General Public License v2.0** ([LICENSE](LICENSE)), matching upstream [CHDK](https://chdk.fandom.com/). The bundled compact bitmap font (`zh_tw16.cjk`) is rasterized from **Source Han Sans TW** (SIL Open Font License 1.1).
