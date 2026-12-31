--[[
@title S120 Timelapse & Astro
@chdk_version 1.4

@param a Interval (sec)
@default a 10
@range a 1 3600

@param b Shots (0=infinite)
@default b 0
@range b 0 9999

@param c Start delay (sec)
@default c 3
@range c 0 300

@param d LongExp sec (0=cam)
@default d 0
@range d 0 600

@param e ISO (0=cam)
@default e 0
@range e 0 6400

@param f LCD off after N
@default f 3
@range f 0 100

@param g Focus Inf (0=no,1=yes)
@default g 0
@range g 0 1
--]]

--[[
====================================================================
Canon PowerShot S120 (1.01a) 專屬縮時攝影 ＆ 星空長曝 Lua 腳本
====================================================================
使用方式：
  1. 先在一般模式將相機架上腳架，建議切到 Canon 原廠 M 模式與固定白平衡
     （避免縮時影片產生亮度／色溫閃爍）。
  2. 按 RING FUNC.（預設 <ALT> 鍵）進入 <ALT> 模式。
  3. 按 MENU -> 腳本 (Script) -> 從檔案載入腳本... -> 選擇 S120_TL.LUA。
  4. 在「腳本參數」調整上方參數：
     - Interval (sec)   : 每張間隔秒數（建議大於快門秒數 + 寫檔時間約 3 秒）
     - Shots (0=inf)    : 總張數，設 0 代表持續拍到按快門停止或低電量自動結束
     - Start delay (sec): 按快門後延遲幾秒開拍，防止手指按壓造成腳架晃動
     - LongExp sec      : 星空／夜間長曝秒數；設 0 表示使用 Canon 原廠快門
     - ISO (0=cam)      : ISO 覆寫值；設 0 表示使用 Canon 原廠 ISO
     - LCD off after N  : 拍完第 N 張後關閉螢幕省電；設 0 表示保持螢幕常亮
     - Focus Inf        : 拍星空／風景設 1 可嘗試鎖定無限遠對焦；一般設 0
  5. 按 MENU 關閉選單（保持在 <ALT> 模式！），完全按下快門鍵開始執行。
  6. 隨時再按一次快門鍵即可安全中止，螢幕會自動恢復亮起。

註：螢幕顯示文字採用英文，避免超出精簡中文字型檔 (zh_tw16.cjk) 字形範圍。
====================================================================
--]]

-- S120 NB-6LH 電池安全下限（mV），低於此值自動停止拍攝避免寫檔斷電
local MIN_BATT_MV = 3450
local lcd_is_off = false
local mf_locked = false

-- 結束或手動按快門中斷時的清理函式（CHDK 會自動呼叫 restore）
function restore()
    if lcd_is_off then
        set_lcd_display(1)
        lcd_is_off = false
    end
    if mf_locked then
        set_mf(0)
        mf_locked = false
    end
end

-- 1. 開拍前確認目前處於拍攝模式（若在回放模式則自動切換）
if get_mode() == false then
    print("Switching to REC mode...")
    set_record(1)
    while get_mode() == false do
        sleep(100)
    end
    sleep(1000)
end

-- 2. 若啟用無限遠對焦（拍星空常用）
if g == 1 then
    if set_mf(1) == 1 then
        mf_locked = true
        sleep(300)
        set_focus(65535)
        sleep(300)
        print("MF locked: Infinity")
    else
        print("Warn: set_mf failed")
    end
end

-- 3. 開拍前防手震倒數
if c > 0 then
    for sec = c, 1, -1 do
        print(string.format("Start in %ds...", sec))
        sleep(1000)
    end
end

-- 計算長曝快門的 APEX96 數值（若 d > 0）
local tv96_override = nil
if d > 0 then
    tv96_override = usec_to_tv96(d * 1000000)
end

local shot = 0
print("S120 Timelapse started")

-- 4. 主拍攝迴圈
while true do
    -- 低電量安全檢查
    local vbatt = get_vbatt()
    if vbatt > 0 and vbatt < MIN_BATT_MV then
        print(string.format("Low batt (%dmV), stop!", vbatt))
        break
    end

    local t_start = get_tick_count()
    shot = shot + 1

    -- 套用單張拍攝覆寫（CHDK 會在該次 shoot() 生效）
    if tv96_override ~= nil then
        set_tv96_direct(tv96_override)
    end
    if e > 0 then
        set_iso_real(e)
    end

    if b > 0 then
        print(string.format("#%d/%d (%dmV)", shot, b, vbatt))
    else
        print(string.format("#%d (%dmV)", shot, vbatt))
    end

    -- 執行拍攝
    shoot()

    -- 拍滿指定張數後關閉 LCD 省電
    if f > 0 and shot == f and not lcd_is_off then
        set_lcd_display(0)
        lcd_is_off = true
    end

    -- 檢查是否已達目標張數
    if b > 0 and shot >= b then
        print("Done! All shots taken.")
        break
    end

    -- 計算剩餘等待時間（扣除本次曝光與寫檔時間）
    local elapsed = get_tick_count() - t_start
    local wait_ms = (a * 1000) - elapsed
    if wait_ms > 0 then
        sleep(wait_ms)
    end
end

restore()
