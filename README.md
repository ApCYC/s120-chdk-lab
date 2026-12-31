---
title: s120-chdk-lab
created: 2026-12-30
tags:
  - canon
  - powershot-s120
  - canon-basic
  - chdk
  - digic6
---

# s120-chdk-lab

針對 **Canon PowerShot S120** 的非破壞性 SD 卡改機實驗室：從原廠內建的 **Canon Basic（`extend.m`）** 腳本入門，逐步進行原廠韌體傾印（ROM Dump）與分析，最終探索移植 **CHDK（Canon Hack Development Kit）** 的可行性。

> 所有實驗皆透過 SD 卡載入至相機記憶體（RAM）執行，**不刷寫原廠韌體、不拆機**；拔出記憶卡重新開機即可恢復原廠狀態。

## 目標相機資訊

| 項目 | 數值 |
| --- | --- |
| 相機型號 | Canon PowerShot S120 |
| CanonModelID | `0x3550000` |
| 確切韌體版本 | `1.01a`（EXIF `FirmwareRevision`: `0x1010100` / `1.01 rev 1.00`） |
| 處理器與系統架構 | DIGIC 6 / DryOS R52（ARM Cortex-R4 / Thumb-2） |
| CHDK 移植參考範本 | `g16`、`sx280hs`（同代 DIGIC 6 / DryOS R52 已完成移植機型） |

## 專案階段規劃

完整進度與檢查清單請見 [技術路線圖](docs/roadmap.md)：

1. **Phase 1 — Canon Basic 入門驗證（已完成）**
   - 準備備用 FAT32 SD 卡並寫入 `SCRIPT` 開機磁區標記。
   - 透過 `script.req` + `extend.m` 驗證 Canon Basic 腳本可於回放模式啟動執行。
2. **Phase 2 — `1.01a` 韌體傾印與逆向分析（已完成）**
   - 完成 `1.01a` 原廠 ROM 傾印至 `dumps/`（已設 `.gitignore` 避免誤傳），紀錄見 [ROM 傾印紀錄](notes/phase2-rom-dump-101a.md)。
   - 使用 `finsig_thumb2` 分析 `1.01a` 函式位址並與 `g16` 完成比對，詳見 [finsig_thumb2 分析與 G16 對照報告](notes/phase2-finsig-and-g16-comparison.md)。
3. **Phase 3 — CHDK 移植至 S120（進行中）**
   - **Stage 3A（已完成，`6bd266c`）**：確認機背綠燈位址 `0xD20B0994`，建立 `loader/s120` 與 `platform/s120` 最小可開機框架，實機成功進入 CHDK 開機畫面與主選單。
   - **Stage 3B（已完成，已通過實機驗證）**：修復間歇性記憶卡錯誤與 `<ALT>` 轉盤退出當機、驗證 `VbattGet` 電壓回報與 UI 位置記憶，且無新增 `ROMLOG.LOG`；詳見 [Stage 3B 穩定性除錯與驗證紀錄](notes/phase3b-stability-fixes.md)。
   - **Stage 3C ＋ 台灣繁體中文介面（進行中）**：並行推進拍攝／寫檔掛鉤（`capt_seq.c`、`filewrite.c`、`firmware_crc_data.h`）以及台灣繁體中文介面（`zh_tw.lng` ＋ UTF-8 CJK 點陣字型引擎）。

## 目錄結構

```text
s120-chdk-lab/
├── README.md               # 專案總覽與硬體規格
├── docs/
│   └── roadmap.md          # 分階段技術路線與檢查清單
├── port/                   # S120 CHDK 移植原始碼（loader/s120、platform/s120）
├── scripts/
│   └── canon-basic/        # Canon Basic 腳本（script.req / extend.m）
├── dumps/                  # 韌體傾印檔放置處（*.BIN 已由 .gitignore 排除）
└── notes/                  # 實機測試紀錄、逆向分析與除錯筆記
```

## 安全原則

- **一律使用備用 SD 卡**：避免誤洗平常存放照片的主記憶卡。
- **唯讀優先**：在尚未完全確認位址與參數前，絕不呼叫任何寫入 Flash ROM 或校正區的底層 Event Procedures。
- **電量充足**：進行韌體傾印或開機測試前確保電池電力充足；若遇當機或黑畫面，拔除電池重裝即可復原。
- **不提交原廠 ROM**：`dumps/*.BIN` 已加入 `.gitignore`，請勿將原廠韌體傾印檔上傳至公開 Git 儲存庫。
