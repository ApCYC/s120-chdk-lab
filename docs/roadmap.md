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

## Phase 3：CHDK 最小可開機版本與功能推進

- [x] 驗證 LED 實體位址（點燈測試：`0xD20B0994` 機背綠燈實測成功）
- [x] 製作 `BOOTDISK` 開機記憶卡（FAT32 `0x1E0` + Lock 防寫開關 + `DISKBOOT.BIN` v11 實測成功）
- [x] 建立 `loader/s120` 並驗證 `DISKBOOT.BIN` 可正常載入啟動（Stage 3A 實測進入 CHDK 開機畫面與主選單！）
- [ ] 建立 `platform/s120`（`boot.c`、`kbd.c`、`lib.c` 已完成並開機驗證；待補 `capt_seq.c`、`filewrite.c`）
- [ ] 逐步驗證核心功能：CHDK 選單顯示（已達成）→ 全按鍵/雙轉盤/拍照驗證 → 覆寫快門/ISO → 間隔攝影腳本（Lua/uBASIC）→ RAW/直方圖
