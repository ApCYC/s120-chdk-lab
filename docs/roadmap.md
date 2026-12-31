---
title: S120 改機與 CHDK 移植路線圖
created: 2026-12-30
tags:
  - canon
  - powershot-s120
  - roadmap
  - chdk
---

# S120 改機與 CHDK 移植路線圖

返回 [專案總覽](../README.md)

## Phase 0：硬體與版本盤點（已完成）

- [x] 確認機型：`Canon PowerShot S120`（`CanonModelID: 0x3550000`）
- [x] 透過照片 EXIF MakerNotes (`0x001e`) 確認確切韌體版本：`1.01a`（`0x1010100`）
- [x] 建立 `s120-chdk-lab` Git 專案與基本目錄結構

## Phase 1：Canon Basic（`extend.m`）啟動驗證

- [x] 準備一張 32GB 以下、FAT32 格式的備用 SD 卡
- [x] 在 Linux 寫入 SD 卡開機磁區 `SCRIPT` 標記（位移 `0x1F0`）
- [x] 建立 `script.req`（內容為 `for DC_scriptdisk`）與最小唯讀 `extend.m`（Hello World 螢幕顯示）
- [x] 以回放模式開機並確認 Canon Basic 腳本成功執行
- [ ] 測試安全唯讀資訊查詢（例如版本資訊／快門數）

## Phase 2：`1.01a` 韌體傾印與工具鏈分析

- [x] 使用 Canon Basic Universal Dumper 傾印 `1.01a` ROM 至 `dumps/PRIMARY.BIN`
- [x] 驗證傾印檔完整性（檔案大小約 67 MB、ROM 起始結構與字串檢查）
- [x] 建立 CHDK 編譯環境（ARM GCC 工具鏈 + CHDK 原始碼）
- [x] 執行 `finsig_thumb2` 分析 `1.01a` 韌體並產出 `stubs_entry.S`
- [x] 比對 `platform/g16` 與 S120 `1.01a` 的記憶體配置、按鍵對應與 LED 位址

## Phase 3：CHDK 移植與功能推進

### Stage 3A：最小可開機框架（已完成，commit `6bd266c`）

- [x] 驗證 LED 實體位址（點燈測試：`0xD20B0994` 機背綠燈實測成功）
- [x] 製作 `BOOTDISK` 開機記憶卡（FAT32 `0x1E0` + Lock 防寫開關 + `DISKBOOT.BIN` v11 實測成功）
- [x] 建立 `loader/s120` 與 `platform/s120` 基礎檔案（`boot.c`、`kbd.c`、`lib.c` 等），驗證 `DISKBOOT.BIN` 成功載入並進入 CHDK 開機畫面與主選單

### Stage 3B：實機穩定性除錯與驗證（已完成）

詳見 [Stage 3B 穩定性除錯與驗證紀錄](../notes/phase3b-stability-fixes.md)：

- [x] 修復間歇性「記憶卡錯誤（Memory card error）」：修正 `task_Startup_my()` 中 `SdPowerOff` 由 `sub_fc0acbaa` 改為 `sub_fc0acae6`（`port/platform/s120/sub/101a/boot.c`）
- [x] 修復 `<ALT>` 模式轉動前後轉盤後退出當機關機（`ASSERT!! RotaryEncoder_Camif.c Line 523`）：修正 `dial_positions` 由 `0x0000fcd0` 改為 `0x0000fce0`（`+0x10`，後轉盤 `0xfce0/0xfce8`、前轉盤 `0xfce4/0xfcec`，`port/platform/s120/sub/101a/stubs_min.S`）
- [x] 驗證電池電壓 `VbattGet`（`0xfc130821` → `0xfc1305f4`）直接回傳 mV（`3000 mV` 參考基準），符合 `main.c` 中 NB-6LH `3400..4150 mV` 設定
- [x] 實機驗證 UI 位置記憶正常，且無新增 `ROMLOG.LOG` 當機紀錄

### Stage 3C：核心拍攝、寫檔、CRC 與日期資料夾 DNG（已完成）

- [x] 補齊拍攝與寫檔掛鉤：`capt_seq.c`（`task_CaptSeq`、`task_ExpDrv`、`nrflag`）、`filewrite.c`（`task_FileWrite`）、RAW 緩衝區位址與 `firmware_crc_data.h`（4 組真實 ROM CRC32）
- [x] 啟用 `CAM_DATE_FOLDER_NAMING = 0x80` 並修正 `GetImageFolder = 0xfc2e6321`（補上 `'A'` 磁碟機代號前綴，根治 `ASSERT!! DriveLetterManager.c Line 105`）
- [x] 實機驗證 **19.29 MB `.DNG`** 成功寫入 Canon 日期資料夾（`DCIM/100___12/`）

### 臺灣繁體中文 UTF-8 CJK 介面（已完成）

- [x] 擴充 `rbf_font.c` 懶載入 1bpp CJK 點陣引擎（維持 100% 相容傳統 8-bit 語系）
- [x] 方案 A 全面去亂碼：擴充 `gui_draw_text.c`、`gui_mbox.c` 支援 3-byte UTF-8 CJK 繪製與寬度計算，並完成 672 筆 `zh_tw.lng` 臺灣繁體中文翻譯與 531 字 `zh_tw16.cjk`（`18,066` bytes）
- [x] 修復 `<ALT>` 快捷鍵說明畫面 byte 截斷亂碼（`gui.c` 新增 `draw_utf8_padded()` 依視覺欄寬安全對齊）

### 後續可選驗證

- [ ] 進階功能實測：覆寫快門／ISO → 間隔攝影腳本（Lua／uBASIC）→ 直方圖與 `fwcrc.flt` 校驗
