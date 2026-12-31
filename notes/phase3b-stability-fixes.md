---
title: S120 1.01a Stage 3B 穩定性除錯與驗證紀錄
created: 2026-12-31
tags:
  - canon
  - powershot-s120
  - chdk
  - debugging
  - digic6
---

# S120 `1.01a` Stage 3B 穩定性除錯與驗證紀錄

返回 [專案總覽](../README.md) ｜ [技術路線圖](../docs/roadmap.md) ｜ [finsig_thumb2 分析與 G16 對照報告](phase2-finsig-and-g16-comparison.md)

## 1. 階段摘要與實機驗證結果

繼 Stage 3A（commit `6bd266c`）成功於 Canon PowerShot S120 `1.01a`（DIGIC 6 / DryOS R52）進入 CHDK 主選單後，Stage 3B 聚焦於開機與操作期間的關鍵穩定性問題除錯。目前以下修正皆已完成實機驗證：

- 間歇性「記憶卡錯誤（Memory card error）」已排除。
- `<ALT>` 模式操作前後轉盤後退出不再觸發當機關機。
- 電池電壓 `VbattGet` 數值單位與範圍已確認無誤。
- CHDK UI 位置記憶正常保存與還原，且測試期間無任何新增 `ROMLOG.LOG` 當機紀錄。

## 2. 修正一：間歇性「記憶卡錯誤（Memory card error）」

- **現象**：開機載入 CHDK 時，間歇性出現相機原生「記憶卡錯誤（Memory card error）」提示，無法正常存取 SD 卡。
- **根因**：`task_Startup_my()` 為了支援 UHS SD 卡偵測而呼叫的 `SdPowerOff` 位址誤植為 `sub_fc0acbaa`，導致 SD 初始化流程異常。
- **修正**：於 `port/platform/s120/sub/101a/boot.c` 的 `task_Startup_my()` 中，將 `SdPowerOff` 修正為 `sub_fc0acae6`（位於 `task_SD1stInit @0xfc0acb31` 之前 `-0x4a`）：

```c
//"    bl      sub_fc063afa\n"    // startdiskboot commented out to avoid boot loop
"    bl      sub_fc0acae6\n"      // SdPowerOff (for UHS SD detection; -0x4a before task_SD1stInit @0xfc0acb31)
```

## 3. 修正二：`<ALT>` 操作轉盤後退出當機關機

- **現象**：進入 `<ALT>` 模式並轉動前／後轉盤後，退出 `<ALT>` 時相機立即當機關機，並留下 `ROMLOG.LOG`：`ASSERT!! RotaryEncoder_Camif.c Line 523`。
- **根因**：`dial_positions` 位址偏移量少算 `0x10`（誤設為 `0x0000fcd0`），導致 CHDK 同步前後轉盤位置時覆寫到錯誤的記憶體欄位，觸發原廠 `RotaryEncoder_Camif.c` 斷言失敗。
- **修正**：於 `port/platform/s120/sub/101a/stubs_min.S` 中，依 `@0xfc071058` 反組譯結果將 `dial_positions` 由 `0x0000fcd0` 修正為 `0x0000fce0`（`+0x10`）：
  - 後轉盤（rear dial）：`0xfce0` / `0xfce8`
  - 前轉盤（front dial）：`0xfce4` / `0xfcec`

```asm
DEF(dial_positions                ,0x0000fce0)           // Verified @0xfc071058 (0xfcd0+0x10: rear 0xfce0/0xfce8, front 0xfce4/0xfcec)
```

## 4. 電池電壓 `VbattGet` 驗證

- 追蹤 `VbattGet`（`0xfc130821` → `0xfc1305f4`）實作，確認其以 `3000 mV` 作為基準並**直接回傳毫伏（mV）**數值。
- 與 `port/platform/s120/main.c` 中針對 NB-6LH 電池設定的 `3400..4150 mV` 範圍完全吻合，無須額外換算係數。

## 5. 下一步（Stage 3C ＋ 台灣繁體中文介面）

Stage 3B 穩定性里程碑達成後，後續工作分為兩條並行主線推進：

1. **Stage 3C 拍攝與寫檔掛鉤**：補齊 `capt_seq.c`、`filewrite.c` 與 `firmware_crc_data.h`。
2. **台灣繁體中文介面**：建立 `zh_tw.lng` 語系檔並實作 UTF-8 CJK 點陣字型引擎。
