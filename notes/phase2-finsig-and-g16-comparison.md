---
title: S120 1.01a finsig_thumb2 分析與 G16 對照報告
created: 2026-12-30
tags:
  - canon
  - powershot-s120
  - chdk
  - finsig-thumb2
  - g16
  - digic6
---

# S120 `1.01a` `finsig_thumb2` 分析與 `g16` 對照報告

返回 [專案總覽](../README.md) ｜ [技術路線圖](../docs/roadmap.md) ｜ [ROM 傾印紀錄](phase2-rom-dump-101a.md)

## 1. 分析產出檔案

已使用 CHDK 最新工具（`finsig_thumb2` + `capdis`，編譯於 CachyOS + Capstone）對 `dumps/PRIMARY_32M.BIN`（Base `0xFC000000`）完成掃描，產出位於 `notes/analysis-101a/`：

- [stubs_entry.S](analysis-101a/stubs_entry.S)（自動辨識出絕大多數 DryOS R52 系統呼叫、Task 與變數）
- [physw_bits.txt](analysis-101a/physw_bits.txt)（硬體按鍵／感測開關位元表）
- [funcs_by_address.csv](analysis-101a/funcs_by_address.csv) 與 [funcs_by_name.csv](analysis-101a/funcs_by_name.csv)

## 2. S120 `1.01a` vs G16 `1.01a` 核心架構對照

兩台同為 2013 年 9 月發布的 **DIGIC 6 / DryOS R52** 雙生機，底層配置高度一致：

| 參數項目 | PowerShot G16 (`1.01a`) | PowerShot S120 (`1.01a`) | 備註 |
| --- | --- | --- | --- |
| `PLATFORMID` (P-ID) | `0x3274` (`12916`) | **`0x3275` (`12917`)** | 位於 `0xFDF20040`（`0xFFF20040`） |
| `PLATFORMOS` / `OSVER` | `dryos` / `52` | **`dryos` / `52`** | `DRYOS version 2.3, release #0052` |
| `DIGIC` / `THUMB_FW` | `60` / `1` | **`60` / `1`** | ARM Cortex-R4 Thumb-2 |
| `NEED_ENCODED_DISKBOOT` | `11` | **`11`**（待點燈驗證） | 同世代編碼版本 |
| `ROMBASEADDR` | `0xFC000000` | **`0xFC000000`** | 32 MiB Flash（鏡像於 `0xFE000000`） |
| 主韌體進入點 | `0xFC020000` | **`0xFC020000`** | 跳至 `0xFC0632CC` |
| `MEMBASEADDR` | `0x8000` | **`0x8000`** | 相同 |
| `MEMISOSTART` | `0x3077E0` | **`0x30BA30`** | BSS 結尾位址（`0xFC020056`） |
| `ARAM_HEAP_START` | `0x006CE000` | **`0x006CE000`** | 完全相同（`@0xFC42F294`） |
| `ARAM_HEAP_SIZE` | `0x00022000` | **`0x00022000`** | 完全相同（`@0xFC42F26E`） |
| RAM code 區段 | `0x010C1000..` | **`0x010C1000..0x010DF4E0`** | 複製自 `0xFCC285CC`（124,128 bytes） |
| RAM data 區段 | `0x00008000..` | **`0x00008000..0x000333E4`** | 複製自 `0xFCBFD1E8`（177,124 bytes） |
| 短按開機旗標 | `*(0x4FFC) = 0x12345678` | **`*(0x4FFC) = 0x12345678`** | 完全相同（`@0xFC0D5C6C`） |
| `CAM_UNCACHED_BIT` | `0x40000000` | **`0x40000000`** | `@0xFC169CB8` |
| `CAM_HAS_ND_FILTER` | 1 | **1** | 具內建 ND 濾鏡與實體光圈 |
| `CAM_HAS_WIFI` | 1 | **1** | 支援 Wi-Fi |
| Propset | `6` | **`6`** | 由 `finsig_thumb2` 判定 |

## 3. LED GPIO 實體位址分析（已由反組譯確認）

由 `LEDDrive`（`0xFC4FF9F1`）→ `task_LEDCon`（`0xFC0DC2A5`）→ `sub_fc081bfc` / `sub_fc081c12` → `sub_fc0dc23c` 反組譯確認：

- GPIO 寫入公式：`*(volatile uint32_t *)(0xD20B0800 + pin * 4) = val`
- 開燈值：`0x004D0002`；關燈值：`0x004C0003`
- **LED 0（機背綠色狀態／電源燈）**：`pin = 0x65` → **`0xD20B0994`**（與 G16 `LED_PR` 完全相同！）
- **LED 4（正面 AF 對焦輔助燈）**：`pin = 0x04` → **`0xD20B0810`**

## 4. 硬體按鍵與感測旗標（`platform_kbd.h` / `kbd.c`）

`SD_READONLY`、`USB`、`BATTCOVER` 與 G16 完全一致：

- `SD_READONLY_FLAG = 0x20000000`（`IDX = 1`）
- `USB_MASK = 0x10000000`（`IDX = 2`）
- `BATTCOVER_FLAG = 0x00000200`（`IDX = 2`）
- `ANALOG_AV_FLAG = 0x00008000`（`IDX = 1`，非反向邏輯）

實體按鍵皆位於 `physw_status[0]`（`0x00034C5C`）：
- `KEY_ZOOM_OUT` (`0x00000002`)、`KEY_ZOOM_IN` (`0x00000004`)、`KEY_VIDEO` (`0x00000008`)
- `KEY_MENU` (`0x00000010`)、`KEY_UP` (`0x00000020`)、`KEY_DOWN` (`0x00000040`)、`KEY_RIGHT` (`0x00000080`)、`KEY_LEFT` (`0x00000100`)、`KEY_SET` (`0x00000200`)
- `0x00000400`（`levent 0x18`，待實機確認，通常為 `KEY_RING_FUNC` 或 `KEY_WIFI`／`KEY_DISP`）
- `KEY_PLAYBACK` (`0x00010000`)、`KEY_POWER` (`0x00020000`)、`KEY_SHOOT_HALF` (`0x00040000`)、`KEY_SHOOT_FULL_ONLY` (`0x00080000`)

## 5. 待補齊的手動 Stubs（Phase 3 準備清單）

`finsig_thumb2` 僅缺 12 個常見函式（皆可參照 `g16/sub/101a/stubs_entry_2.S` 的規則用 `capdis` 補齊）：
- `LockMainPower` / `UnlockMainPower` / `SetAutoShutdownTime`
- `PostLogicalEventToUI` / `PostLogicalEventForNotPowerType` / `levent_table`
- `Restart`（已定位在 `0xFC0D5C50` 附近）
- `RenameFile_Fut`、`SetFileAttributes`、`SetFileTimeStamp`、`SetParameterData`
- `SetHPTimerAfterNow`、`reboot_fw_update`
