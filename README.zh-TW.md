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
├── README.md                 # 英文總覽、避坑指南與建置說明
├── README.zh-TW.md           # 臺灣繁體中文總覽
├── docs/
│   ├── roadmap.md            # 分階段技術路線與檢查清單
│   ├── user-guide.md         # S120 CHDK 實戰操作手冊與 7 大功能教學（英文）
│   └── user-guide.zh-TW.md   # S120 CHDK 實戰操作手冊與 7 大功能教學（臺灣繁體中文）
├── patches/
│   ├── chdk-s120-build.patch # 上游 CHDK 建置修正補丁（GCC 14–16、Thumb-2 模組、camera_list.csv）
│   └── localbuildconf.inc.example # 現成可用的 localbuildconf.inc 範本
├── port/
│   ├── loader/s120/          # S120 1.01a 載入器（loader）
│   └── platform/s120/        # S120 1.01a 平台移植碼（boot, kbd, shooting, capt_seq, filewrite, CRC）
├── scripts/
│   ├── build.sh              # 一鍵拉取 CHDK、套用所有補丁、建置（可選 --package 打包）
│   ├── package_release.py    # 打包 GitHub Releases 用 SD 卡開箱即用包（不含原廠 ROM）
│   ├── blinker/              # 獨立 LED GPIO 點燈測試（0xD20B0994）
│   ├── canon-basic/          # Canon Basic 腳本（script.req, extend*.m, script_disk_tool.py）
│   ├── lua/                  # S120 專屬 CHDK Lua 腳本（如 s120_tl.lua 縮時與星空長曝）
│   └── zh-tw/                # zh_tw.lng, zh_tw16.cjk, build_cjk_font.py, rbf_font_utf8.patch
├── notes/                    # 傾印紀錄、finsig/G16 對照與 Stage 3B 除錯筆記
├── dumps/                    # 本機 ROM 傾印檔目錄（*.BIN 已由 .gitignore 排除）
└── dist/                     # 本機打包釋出壓縮檔輸出目錄（已由 .gitignore 排除）
```

## 快速開始（下載 Release 開箱即用，免編譯）

如果你只是想在 **Canon PowerShot S120（`1.01a`）** 上直接體驗 CHDK 與臺灣繁體中文介面，**不需要安裝編譯環境**：

1. 前往本專案的 **GitHub Releases** 頁面，下載預先編譯並通過實機驗證的 **`s120-101a-chdk-zh_tw.zip`**（僅含 GPL-2.0 CHDK 產物與繁中語系字型，不含任何 Canon 原廠 ROM）。
2. 準備一張備用 **FAT32 SD 卡**（建議 32 GB 以下），並在開機磁區位移 `0x1E0` 寫入 `BOOTDISK` 標記（可使用 `scripts/canon-basic/script_disk_tool.py`、STICK 或 EOScard）。
3. 將壓縮檔內容直接解壓至 **SD 卡根目錄**，確認包含 `DISKBOOT.BIN`、`CHDK/MODULES/*.flt`、`CHDK/LANG/zh_tw.lng` 與 `CHDK/FONTS/zh_tw16.cjk`。
4. 將 SD 卡側邊的實體 **防寫開關撥至 LOCK**（CHDK 會於軟體層忽略唯讀狀態，不影響正常存檔與 DNG 拍攝）。
5. 開機進入 CHDK 後，依序操作：
   `<ALT>`（預設為 `RING FUNC.` 鍵）→ `MENU` → `CHDK Settings` → `Menu Settings` → `Language...` → 選擇 **`ZH_TW.LNG`**（`zh_tw16.cjk` 會自動懶載入，無須另外手動指定字型檔）。

> 裝好後不知道怎麼開始玩？請直接參考 **[S120 CHDK 實戰操作手冊與 7 大功能教學](docs/user-guide.zh-TW.md)**（[English Version](docs/user-guide.md)）。

## 從原始碼建置（一鍵腳本）

前置工具：`git`、`make`、`python3`、主機端 `gcc`/`g++` 以及 `arm-none-eabi-gcc` / `arm-none-eabi-binutils` / `arm-none-eabi-newlib`。

我們在移植過程踩過的編譯器與 Makefile 坑都已整理進 `patches/chdk-s120-build.patch` 與 `patches/localbuildconf.inc.example`。直接執行一鍵腳本即可自動拉取官方 CHDK、套用全部補丁並單執行緒建置：

```bash
# 自動拉取官方 CHDK（若尚未存在）、同步 S120 移植碼、套用所有補丁並建置
./scripts/build.sh

# 建置完成後，順便打包 SD 卡開箱即用包 dist/s120-101a-chdk-zh_tw.zip
./scripts/build.sh --package

# 若已建置過、只想重新打包壓縮檔（免重編）
python3 scripts/package_release.py
```

> 若修改過 `scripts/zh-tw/zh_tw.lng`，請先執行 `python3 scripts/zh-tw/build_cjk_font.py` 重新產生 `zh_tw16.cjk`，再跑 `./scripts/build.sh`。

## 避坑指南（一路走來的除錯紀錄與解法）

以下整理本專案在 S120 `1.01a` 開發與實機測試過程踩過的所有關鍵坑，相關修正皆已直接內建於 `port/`、`patches/` 與 `scripts/`，讓後續接手或自行編譯的玩家不用重踩一次：

| 領域 | 現象／踩到的坑 | 根本原因 | 已內建的解法 |
| :--- | :--- | :--- | :--- |
| **建置（平行編譯）** | 使用 `make -j` 時隨機出現標頭檔缺失或連結失敗 | 上游 CHDK Makefile 存在平行建置競爭條件 | 一律單執行緒執行 `make`（`scripts/build.sh` 已內建處理）。 |
| **建置（GCC 14–16 檢查）** | 新版 ARM GCC 直接被 CHDK 版本檢查擋掉中斷 | 上游 Makefile 預設僅放行舊版 GCC | `patches/localbuildconf.inc.example` 加入 `DISABLE_GCC_VERSION_CHECK=1`。 |
| **建置（預設 C23 語法）** | GCC 15/16 編譯舊 C 原始碼時報錯 | 新版 GCC 預設改採 C23 標準 | `patches/chdk-s120-build.patch` 於 `arm_rules.inc` 加入 `-std=gnu17`。 |
| **建置（Thumb-2 模組）** | Thumb-2 `.flt` 動態模組可能觸發尾呼叫最佳化異常 | 長跳轉邊界上的 sibling-call 最佳化問題 | `patches/chdk-s120-build.patch` 於 `makefile_modules.inc` 加入 `-fno-optimize-sibling-calls`。 |
| **建置（`camera_list.csv`）** | 部分 CHDK 腳本或建置目標認不得 `s120 101a` | 上游 `camera_list.csv` 尚未登錄 `s120` | `patches/chdk-s120-build.patch` 補上 `s120,101a,ALPHA,,`。 |
| **開機（記憶卡錯誤）** | 開機間歇性跳出原生「記憶卡錯誤（Memory card error）」 | `task_Startup_my()` 中的 `SdPowerOff` 誤植為 `sub_fc0acbaa` | `port/platform/s120/sub/101a/boot.c` 修正為 `sub_fc0acae6`（詳見 [Stage 3B 筆記](notes/phase3b-stability-fixes.md)）。 |
| **轉盤（`<ALT>` 當機）** | `<ALT>` 轉動轉盤後退出立即當機關機（`ASSERT!! RotaryEncoder_Camif.c Line 523`） | `dial_positions` 位址偏移少算 `0x10`（誤設為 `0x0000fcd0`） | `port/platform/s120/sub/101a/stubs_min.S` 修正為 `0x0000fce0`（詳見 [Stage 3B 筆記](notes/phase3b-stability-fixes.md)）。 |
| **DNG／日期資料夾** | 拍 DNG 寫入 Canon 日期資料夾時當機（`ASSERT!! DriveLetterManager.c Line 105`） | `GetImageFolder` 指向的版本未帶 `'A'` 磁碟機代號前綴 | `port/platform/s120/` 將 `GetImageFolder` 指向 `0xfc2e6321` 並啟用 `CAM_DATE_FOLDER_NAMING = 0x80`。 |
| **UTF-8 中文介面** | `<ALT>` 說明畫面與對話框出現中文字截斷亂碼或排版錯位 | 原生 8-bit `draw_string` 以位元組數而非顯示欄寬計算截斷與補白 | `scripts/zh-tw/rbf_font_utf8.patch` 實作 `cjk_utf8_decode_next`、`cjk_utf8_line_cols`、`draw_utf8_padded`。 |

## 安全原則與免責聲明

- **非破壞性原則**：所有程式碼皆僅載入至相機 RAM，絕不呼叫未知的 Flash 寫入型 Event Procedures。
- **不包含原廠韌體**：原廠 ROM 傾印檔（`dumps/*.BIN`）已於 `.gitignore` 排除，不會上傳至版本庫。
- **風險自負**：請一律使用備用 SD 卡並確保電池電量充足；若測試過程遇當機，拔除並重裝電池即可復原。

## 授權條款

本專案（包含 `port/` 內的 S120 CHDK 移植碼與 `scripts/zh-tw/` 的 UTF-8 CJK 介面補丁）採用 **GNU General Public License v2.0**（[LICENSE](LICENSE)），與上游 [CHDK](https://chdk.fandom.com/) 授權一致。內附精簡點陣字型檔（`zh_tw16.cjk`）係由 **思源黑體（Source Han Sans TW）**（SIL Open Font License 1.1）點陣化產生。
