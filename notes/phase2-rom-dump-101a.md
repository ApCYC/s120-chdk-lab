---
title: S120 1.01a 韌體傾印驗證紀錄
created: 2026-12-30
tags:
  - canon
  - powershot-s120
  - firmware-dump
  - dryos-r52
  - digic6
---

# S120 `1.01a` 韌體傾印驗證紀錄

返回 [專案總覽](../README.md) ｜ [技術路線圖](../docs/roadmap.md)

## 1. 傾印檔案基本資訊

- **來源腳本**：[extend_dumper_s120.m](../scripts/canon-basic/extend_dumper_s120.m)
- **輸出檔案**：`dumps/PRIMARY.BIN`（已由 `.gitignore` 排除）
- **傾印範圍**：`0xFC000000` ～ `0xFFFFFFFB`
- **精確大小**：`67,108,860` bytes（`0x03FFFFFC`，約 64 MiB）
- **SHA-256**：`8f73fbffa765f553fd095af9338fb0ea933374ae97771565d8214f8ac3f73311`
- **鏡像完整性檢查**：`[0xFC000000..0xFDFFFFFB] == [0xFE000000..0xFFFFFFFB]` → **完全一致（0 byte 差異）**

> 結論：S120 內部實體 Flash ROM 為 **32 MiB（`0x02000000` bytes）**，映射於 `0xFC000000..0xFDFFFFFF`，並完整鏡像於 `0xFE000000..0xFFFFFFFF`。兩份鏡像逐位元完全吻合，確認本次傾印無任何讀寫損毀。

## 2. 關鍵韌體字串與位址

| 項目 | 位址（ROM Base `0xFC000000`） | 內容 |
| --- | --- | --- |
| 機型名稱 | `0xFDF201E0` | `Canon PowerShot S120` |
| 韌體版本 | `0xFC14FC4D` | `Firmware Ver GM1.01A` |
| 版本顯示字串 | `0xFC14FC24` | `Firmware Version 1.01` |
| 建置日期 | `0xFC14FC0C` | `Sep 13 2013` |
| 作業系統版本 | `0xFC544120` | `DRYOS version 2.3, release #0052` |
| 主韌體入口點 | `0xFC020000` | `00 f0 04 b8`（Thumb-2 `b.w`）+ `gaonisoy`（`0xFC020004`） |
| Bootloader 啟動字串 | `0xFC0006A0` | `@DISKBOOT.BIN` / `DISKBOOT.BIN is started.` |
| 開機磁區標記字串 | `0xFC31ABD0` / `0xFC319F70` | `BOOTDISK` / `SCRIPT` |

## 3. ROM 區塊分佈（前 32 MiB）

| 位址範圍 | 大小 | `0xFF` 比例 | 備註 |
| --- | --- | --- | --- |
| `0xFC000000..0xFC3FFFFF` | 4 MiB | 3.9% | Bootloader（`0xFC000000`）+ 主韌體程式段（`0xFC020000` 起） |
| `0xFC400000..0xFC7FFFFF` | 4 MiB | 2.0% | 程式段、字串表、DryOS 核心 |
| `0xFC800000..0xFCBFFFFF` | 4 MiB | 0.9% | 韌體資料與資源 |
| `0xFCC00000..0xFCFFFFFF` | 4 MiB | 93.2% | 尾段資料與空白 Flash |
| `0xFD000000..0xFD3FFFFF` | 4 MiB | 100.0% | 空白 Flash |
| `0xFD400000..0xFD7FFFFF` | 4 MiB | 65.0% | 資源／字型區前段 |
| `0xFD800000..0xFDBFFFFF` | 4 MiB | 25.9% | 多國語言字型（`.ccf`）與 UI 資源 |
| `0xFDC00000..0xFDFFFFFF` | 4 MiB | 88.3% | 尾部參數／字串與空白 Flash |

## 4. 本機建置工具現況（CachyOS）

- 已安裝：`gcc`、`g++`、`make`、`git`、`curl`、`python3`（可直接編譯 CHDK 主機分析工具 `finsig_thumb2` 與 `capdis`）。
- 尚未安裝：`arm-none-eabi-gcc`（Phase 3 編譯 `DISKBOOT.BIN` 時需安裝 `arm-none-eabi-gcc arm-none-eabi-binutils arm-none-eabi-newlib`）。
