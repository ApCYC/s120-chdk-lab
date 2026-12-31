---
title: s120-chdk-lab（臺灣繁體中文）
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

[![English](https://img.shields.io/badge/Language-English-lightgrey.svg)](README.md)
[![繁體中文（臺灣）](https://img.shields.io/badge/Language-繁體中文（臺灣）-blue.svg)](README.zh-TW.md)

[![License: GPL v2](https://img.shields.io/badge/License-GPL_v2-green.svg)](LICENSE)
![Canon S120](https://img.shields.io/badge/Canon%20S120-1.01a%20%28DIGIC%206%29-red.svg)
![CHDK Port](https://img.shields.io/badge/CHDK%20Port-實機驗證通過-brightgreen.svg)

針對 **Canon PowerShot S120（`1.01a`，DIGIC 6 / DryOS R52）** 的非破壞性 SD 卡改機與 **CHDK（Canon Hack Development Kit）** 移植專案：從 Canon Basic（`extend.m`）腳本驗證與原廠 ROM 傾印出發，一路完成具備實拍／寫檔／DNG 輸出能力且通過實機驗證的 CHDK 移植，並額外實作輕量 **臺灣繁體中文 UTF-8 CJK 點陣字型介面**。

> 所有程式碼皆由 SD 卡載入相機記憶體（RAM）執行，**不刷寫原廠韌體、不拆機**；解鎖或拔出記憶卡重新開機即可 100% 恢復原廠狀態。

## 目標相機規格

| 項目 | 數值 |
| --- | --- |
| 相機型號 | Canon PowerShot S120 |
| CanonModelID / P-ID | `0x3550000` / `0x3275`（`12917`） |
| 韌體版本 | `1.01a`（`GM1.01A`，EXIF `0x1010100`，建置日期 `Sep 13 2013`） |
| 處理器與系統架構 | DIGIC 6 / DryOS R52（`DRYOS version 2.3, release #0052`，ARM Cortex-R4 / Thumb-2） |
| Flash ROM | 32 MiB（`0xFC000000..0xFDFFFFFF`，鏡像於 `0xFE000000..0xFFFFFFFF`） |
| `DISKBOOT.BIN` 編碼 | Dancingbits v11 |
| 參考雙生機型 | `g16`（`1.01a`）、`sx280hs` |

## 目前進度總覽

所有核心里程碑皆已在 **S120 `1.01a` 實機驗證通過**，完整檢查清單見 [技術路線圖](docs/roadmap.md)：

1. **Phase 1 — Canon Basic 入門驗證（已完成）**
   - 於 FAT32 備用 SD 卡寫入 `SCRIPT` 開機磁區標記（位移 `0x1F0`）。
   - 成功於回放模式執行唯讀 `script.req` + `extend.m`。
2. **Phase 2 — `1.01a` 韌體傾印與逆向分析（已完成）**
   - 傾印 64 MiB 鏡像位址空間（`67,108,860` bytes），確認前後 32 MiB 逐位元完全一致（[ROM 傾印紀錄](notes/phase2-rom-dump-101a.md)）。
   - 使用 `finsig_thumb2` 與 `capdis` 對照 `g16`，完成 DryOS R52 函式、記憶體配置、按鍵與 LED GPIO（`0xD20B0994`）定位（[finsig_thumb2 分析與 G16 對照報告](notes/phase2-finsig-and-g16-comparison.md)）。
3. **Phase 3A — 最小可開機框架（已完成）**
   - 透過 `BOOTDISK`（`0x1E0`）+ SD 防寫鎖定開關完成機背綠燈點燈驗證。
   - 建立 `loader/s120` 與基礎 `platform/s120`（`boot.c`、`kbd.c`、`lib.c`），成功開機進入 CHDK 畫面與主選單。
4. **Phase 3B — 實機穩定性除錯與驗證（已完成）**
   - 修復間歇性「記憶卡錯誤（Memory card error）」（`boot.c` 的 `SdPowerOff`：`sub_fc0acbaa` → `sub_fc0acae6`）。
   - 修復 `<ALT>` 模式轉動轉盤後退出當機關機（`ASSERT!! RotaryEncoder_Camif.c Line 523`；`stubs_min.S` 的 `dial_positions`：`0x0000fcd0` → `0x0000fce0`）。
   - 驗證 `VbattGet`（`0xfc130821` → `0xfc1305f4`）直接回傳 mV（符合 NB-6LH `3400..4150 mV`）、UI 位置記憶正常，且無新增 `ROMLOG.LOG` 當機（[Stage 3B 除錯與驗證紀錄](notes/phase3b-stability-fixes.md)）。
5. **Phase 3C — 核心拍攝、寫檔、CRC 與 DNG 實拍（已完成）**
   - 完成 `capt_seq.c`（`task_CaptSeq`、`task_ExpDrv`、`nrflag`）、`filewrite.c`（`task_FileWrite`）、RAW 緩衝區位址（`active_raw_buffer`、`raw_buffers`、`raw_buffers_jpeg`）與 4 組真實 ROM CRC32（`firmware_crc_data.h`）。
   - 啟用 `CAM_DATE_FOLDER_NAMING = 0x80`，並將 `GetImageFolder` 指向含 `'A'` 磁碟機代號前綴的 `0xfc2e6321`（根治 `ASSERT!! DriveLetterManager.c Line 105`）。
   - 實機成功拍攝並輸出 **19.29 MB `.DNG`** 至 Canon 日期資料夾（`DCIM/100___12/`）。
6. **臺灣繁體中文 UTF-8 CJK 介面（已完成）**
   - 擴充 CHDK 既有 8-bit 字型引擎（`rbf_font.c`、`gui_draw_text.c`、`gui_mbox.c`、`gui.c`），加入輕量懶載入 1bpp CJK 點陣引擎（`cjk_utf8_decode_next`、`cjk_utf8_line_cols`、`draw_utf8_padded`），徹底消除 `<ALT>` 說明畫面與對話框截斷亂碼，並維持 100% 相容傳統 8-bit `.lng`。
   - 提供完整臺灣繁體中文攝影慣用語翻譯 `scripts/zh-tw/zh_tw.lng`（672 筆 ID）與精簡思源黑體 16×16 1bpp 字型 `scripts/zh-tw/zh_tw16.cjk`（531 字形，`18,066` bytes）。

## 目錄結構

```text
s120-chdk-lab/
├── README.md                 # 英文總覽與建置說明
├── README.zh-TW.md           # 臺灣繁體中文總覽
├── docs/
│   └── roadmap.md            # 分階段技術路線與檢查清單
├── port/
│   ├── loader/s120/          # S120 1.01a 載入器（loader）
│   └── platform/s120/        # S120 1.01a 平台移植碼（boot, kbd, shooting, capt_seq, filewrite, CRC）
├── scripts/
│   ├── blinker/              # 獨立 LED GPIO 點燈測試（0xD20B0994）
│   ├── canon-basic/          # Canon Basic 腳本（script.req, extend*.m, script_disk_tool.py）
│   └── zh-tw/                # zh_tw.lng, zh_tw16.cjk, build_cjk_font.py, rbf_font_utf8.patch
├── notes/                    # 傾印紀錄、finsig/G16 對照與 Stage 3B 除錯筆記
└── dumps/                    # 本機 ROM 傾印檔目錄（*.BIN 已由 .gitignore 排除）
```

## 從原始碼建置

前置工具：`git`、`make`、`python3`、主機端 `gcc`/`g++` 以及 `arm-none-eabi-gcc` / `arm-none-eabi-binutils` / `arm-none-eabi-newlib`。

```bash
# 1. 取得本專案並在目錄內拉取 CHDK 官方原始碼（dumps/ 與 chdk/ 均已忽略）
cd /path/to/s120-chdk-lab
git clone https://github.com/CHDK/chdk.git chdk

# 2. 複製 S120 1.01a 移植檔案至 chdk/
cp -r port/loader/s120 chdk/loader/s120
cp -r port/platform/s120 chdk/platform/s120

# 3. 套用 UTF-8 CJK 介面補丁並複製語系與字型檔
git -C chdk apply ../scripts/zh-tw/rbf_font_utf8.patch
mkdir -p chdk/CHDK/LANG chdk/CHDK/FONTS
cp scripts/zh-tw/zh_tw.lng chdk/CHDK/LANG/zh_tw.lng
cp scripts/zh-tw/zh_tw16.cjk chdk/CHDK/FONTS/zh_tw16.cjk

# 4. 單執行緒建置（請勿使用 -j，避免 CHDK Makefile 平行競爭錯誤）
make -C chdk PLATFORM=s120 PLATFORMSUB=101a clean
make -C chdk PLATFORM=s120 PLATFORMSUB=101a fir
```

> **建置注意事項（GCC 16 與單執行緒）**
> - 請務必使用單執行緒 `make`（**不要加 `-j`**），避免自動產生的標頭檔或連結步驟發生競爭錯誤。
> - 若使用較新的工具鏈（如 GCC 16），可視需要於 `arm_rules.inc` / `makefile_modules.inc` 放寬新增的預設警告或 C 標準檢查。
> - 若修改 `scripts/zh-tw/zh_tw.lng`，請重跑 `python3 scripts/zh-tw/build_cjk_font.py` 重新產生 `zh_tw16.cjk`。

## SD 卡準備與切換 `ZH_TW.LNG`

1. 準備一張備用 **FAT32 SD 卡**（建議 32 GB 以下），並在開機磁區位移 `0x1E0` 寫入 `BOOTDISK` 標記（可用 `scripts/canon-basic/script_disk_tool.py` 協助檢查／設定）。
2. 將建置產物複製至 SD 卡（請將 `/run/media/$USER/CANON_DC` 替換為實際掛載路徑）：

```bash
SD="/run/media/$USER/CANON_DC"
cp chdk/bin/DISKBOOT.BIN "$SD/"
mkdir -p "$SD/CHDK/MODULES" "$SD/CHDK/LANG" "$SD/CHDK/FONTS"
cp chdk/CHDK/MODULES/*.flt "$SD/CHDK/MODULES/"
cp chdk/CHDK/LANG/zh_tw.lng "$SD/CHDK/LANG/"
cp chdk/CHDK/FONTS/zh_tw16.cjk "$SD/CHDK/FONTS/"
sync
```

3. 將 SD 卡側邊的實體 **防寫開關撥至 LOCK**（CHDK 會於軟體層忽略唯讀狀態，不影響正常存檔）。
4. 開機進入 CHDK 後，依序操作：
   `<ALT>` → `MENU` → `CHDK Settings` → `Menu Settings` → `Language...` → 選擇 **`ZH_TW.LNG`**。
   （`zh_tw16.cjk` 會自動懶載入，無須另外手動指定字型檔。）

## 安全原則與免責聲明

- **非破壞性原則**：所有程式碼皆僅載入至相機 RAM，絕不呼叫未知的 Flash 寫入型 Event Procedures。
- **不包含原廠韌體**：原廠 ROM 傾印檔（`dumps/*.BIN`）已於 `.gitignore` 排除，不會上傳至版本庫。
- **風險自負**：請一律使用備用 SD 卡並確保電池電量充足；若測試過程遇當機，拔除並重裝電池即可復原。

## 授權條款

本專案（包含 `port/` 內的 S120 CHDK 移植碼與 `scripts/zh-tw/` 的 UTF-8 CJK 介面補丁）採用 **GNU General Public License v2.0**（[LICENSE](LICENSE)），與上游 [CHDK](https://chdk.fandom.com/) 授權一致。內附精簡點陣字型檔（`zh_tw16.cjk`）係由 **思源黑體（Source Han Sans TW）**（SIL Open Font License 1.1）點陣化產生。
