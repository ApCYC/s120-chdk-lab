---
title: Canon PowerShot S120 CHDK Practical User Guide
created: 2026-12-31
tags:
  - canon
  - powershot-s120
  - chdk
  - user-guide
  - tutorial
---

# Canon PowerShot S120 (`1.01a`) CHDK Practical User Guide

[![English](https://img.shields.io/badge/Language-English-blue.svg)](user-guide.md)
[![繁體中文（臺灣）](https://img.shields.io/badge/Language-繁體中文（臺灣）-lightgrey.svg)](user-guide.zh-TW.md)

A hands-on manual tailored for the **Canon PowerShot S120 (`1.01a`)** running this repository's CHDK build. It covers how CHDK coexists with the stock Canon firmware, S120 button mappings, **step-by-step tutorials for the 7 best CHDK features**, a technical answer on in-camera LUT previews, and common pitfalls to avoid.

---

## 1. Core Concept: How CHDK Coexists with Canon's Stock Menu

CHDK runs purely in camera RAM from the SD card—it never flashes or modifies Canon's internal firmware. It uses a single toggle key (**`<ALT>`**, which defaults to **`RING FUNC.`** on the S120) to switch between two worlds:

| Mode | On-Screen Indicator | Who Controls the Buttons? | Purpose |
| :--- | :--- | :--- | :--- |
| **Normal Mode (Stock Canon)** | None | Canon firmware | Everyday shooting, P/Av/Tv/M modes, Canon `MENU` / `FUNC.SET`, playback. |
| **`<ALT>` Mode (CHDK)** | **`<ALT>`** badge at bottom | CHDK | Opening the CHDK menu, starting/stopping Lua scripts, CHDK shortcuts. |

### How "Overrides" Work
- **Hands-off by default**: If no CHDK overrides are enabled, the camera behaves 100% like stock Canon.
- **Selective takeover**: When you enable an override (e.g., `30s` shutter speed or forced internal `ND Filter`), CHDK intercepts and replaces only that parameter at capture time; every other setting still follows Canon's dials and menu.
- **Instant revert**: Unlock or remove the SD card and reboot to return to 100% stock Canon firmware.

---

## 2. S120 Physical Button Reference

> On the S120, the default `<ALT>` button is **`RING FUNC.`** (Control Ring Function button). You can reassign it to `Video` or `Playback` in CHDK Settings.

| Button | Normal Mode (Stock Canon) | `<ALT>` Mode (CHDK) |
| :--- | :--- | :--- |
| **Short press `RING FUNC.`** (default `<ALT>`) | Enter **`<ALT>` Mode** | Exit **`<ALT>` Mode** |
| **Long press `RING FUNC.`** | Original Canon `RING FUNC.` action | — |
| **`MENU`** | Open Canon stock menu | **Open / close CHDK Main Menu** |
| **`FUNC.SET`** | Open Canon quick menu | In `<ALT>` screen: **Script menu**; inside menu: **Select / confirm** |
| **Up / Down** (or rear/front dial) | Stock Canon function | Navigate menu items |
| **Left / Right** | Stock Canon function | Toggle options (`[●]` on / `[ ]` off) or adjust values |
| **Zoom lever** | Optical zoom | Change **step size** (`×1` / `×10` / `×100`) while editing menu values |
| **Full shutter press** | Take a normal photo | **Start / stop the currently loaded script** |

### First 3 Things to Configure
1. **Switch Language (optional, for Taiwan Traditional Chinese)**
   Press `RING FUNC.` (`<ALT>`) → `MENU` → `CHDK Settings` → `Menu Settings` → `Language...` → select **`ZH_TW.LNG`**.
2. **Enable "Disable Overrides on Startup" (Highly Recommended)**
   `<ALT>` → `MENU` → `Enhanced Photo Operations` → enable **`Disable Overrides on Startup`** and **`Disable Bracketing on Startup`**. This prevents yesterday's long-exposure setting from ruining today's daylight shots.
3. **Customize the `<ALT>` Button (Optional)**
   If you use `RING FUNC.` often, switch `<ALT>` to another key: `<ALT>` → `MENU` → `CHDK Settings` → `ALT Mode Button` → pick `RingFunc`, `Video`, or `Playback`.

---

## 3. Step-by-Step Tutorials: The 7 Best CHDK Features for S120

### Feature 1: Beyond-Stock Exposure Overrides (Ultra-Long Exposures & Internal ND Filter)

#### A. Ultra-Long Exposures (Star Trails / Astrophotography — e.g., 30s or 60s)
1. Switch the S120 to Canon **M** or **Tv** mode, mount it on a tripod, and lock focus.
2. Press `RING FUNC.` (`<ALT>`) → `MENU` → **`Enhanced Photo Operations`**.
3. Ensure **`Disable Overrides`** is set to **`Off`**.
4. Set **`Override Tv type`** to **`LongExp`**.
5. Set **`Override Tv`** to your desired exposure (e.g., `00:00:30` for 30 seconds).
6. Press `MENU` to close the menu, then press `RING FUNC.` to **exit `<ALT>` mode** (you should see a red `TV:30` override indicator in the top-left).
7. Press the shutter button to shoot!
8. **Turn it off when done**: Set `Override Tv type` back to `Off` (or reboot if startup-disable is enabled).

#### B. Manual Control of the Built-in ND Filter (f/1.8 in Bright Sun / Silky Waterfalls)
1. `<ALT>` → `MENU` → **`Enhanced Photo Operations`**.
2. Set **`ND Filter State`**:
   - `In`: Forces the physical ND filter into the optical path (~3 stops darker).
   - `Out`: Forces the ND filter out.
   - `Off`: Returns control to stock Canon firmware.
3. Exit `<ALT>` and shoot normally. Reset to `Off` when finished.

---

### Feature 2: Bracketing in Continuous Mode (Auto HDR & Macro Focus Stacking)

#### A. Automatic Multi-Shot HDR Exposure Bracketing
1. In Canon's stock menu, set the Drive Mode to **Continuous**.
2. `<ALT>` → `MENU` → **`Enhanced Photo Operations`** → **`Bracketing in Continuous Mode`**.
3. Set **`Tv bracketing value`** (e.g., `1 Ev` or `2 Ev`).
4. Set **`Bracketing type`** to **`+/-`** (shoots normal, darker, brighter, etc.).
5. Exit `<ALT>`, then hold the shutter button to fire 3 or 5 bracketed frames for HDR merging.

#### B. Macro Focus Stacking (Subject Distance Bracketing)
1. Switch Canon to **Manual Focus (MF)** and **Continuous** drive mode, focusing on the closest edge of your subject.
2. `<ALT>` → `MENU` → **`Enhanced Photo Operations`** → **`Bracketing in Continuous Mode`**.
3. Set **`Subj. Dist. Bracket Value`** (e.g., `5` or `10` mm for close-ups) and **`Bracketing type`** to **`+`** (steps focus farther away per frame).
4. Exit `<ALT>`, mount on a tripod, and hold the shutter to capture a focus stack.

---

### Feature 3: Lua / uBASIC Script Automation (Timelapse & Motion Detection)

Ready-to-use scripts live in `CHDK/SCRIPTS/` on the SD card, including this repository's custom **`S120_TL.LUA`** timelapse & astrophotography script as well as upstream `interval.lua`, `motion.lua`, and `hdr.lua`.

#### How to Run the Custom S120 Timelapse & Astro Script (`S120_TL.LUA`)
1. In normal mode, lock exposure, focus, and white balance (Canon **M** mode + fixed WB avoids timelapse flicker).
2. Press `RING FUNC.` to enter **`<ALT>` mode**.
3. Press `MENU` → **`Script`** → **`Load Script from File...`** → select **`S120_TL.LUA`** (source: [`scripts/lua/s120_tl.lua`](../scripts/lua/s120_tl.lua)).
4. Adjust parameters under **`Script Parameters`**:
   - `Interval (sec)`: Seconds between shots (should exceed shutter time + ~3s write time).
   - `Shots (0=infinite)`: Total frames (`0` runs until stopped or low-battery safety cutoff at `3450 mV`).
   - `Start delay (sec)`: Initial countdown to avoid tripod shake (default `3`).
   - `LongExp sec (0=cam)`: Optional long-exposure shutter override in seconds (e.g., `20`, `30`, `60`); `0` uses Canon's setting.
   - `ISO (0=cam)`: Optional ISO override (e.g., `800`, `1600`); `0` uses Canon's setting.
   - `LCD off after N`: Turns off LCD backlight after N shots to save battery (auto-restores on exit/abort).
   - `Focus Inf (0=no,1=yes)`: Set `1` to lock manual focus to infinity for astrophotography.
5. Press `MENU` to leave the menu—**stay inside `<ALT>` mode!**
6. **Press the shutter button fully** to start the script.
7. Press the **shutter button again** at any time to abort safely, then press `RING FUNC.` to exit `<ALT>`.

> **Motion Detection (`MOTION.LUA`)** works identically: load `MOTION.LUA`, aim at lightning, fireworks, or wildlife, stay in `<ALT>`, and press the shutter to arm millisecond-fast motion triggering.

---

### Feature 4: Pro Live Overlays (Histogram, Zebra, DOF Calculator & Exact Voltage)

- **Live Histogram**: `<ALT>` → `MENU` → **`Histogram Parameters`** → **`Show Live Histogram`** (`Always` or `Shoot`; choose `RGB` or `Y`).
- **Zebra Over/Under-Exposure Warning**: `<ALT>` → `MENU` → **`Zebra Parameters`** → **`Draw Zebra`** (highlights clipped shadows/highlights on half-shutter press).
- **DOF Calculator (Hyperfocal Street Photography)**: `<ALT>` → `MENU` → **`OSD Parameters`** → **`Show DOF Calculator`** (`Separate`). Half-pressing the shutter displays Subject Distance (`S`), Hyperfocal Distance (`HYP`), and Near/Far limits (`NL` / `FL`).
- **Exact Battery Voltage (mV) & Layout Editor**:
  - `<ALT>` → `MENU` → **`OSD Parameters`** → **`Battery`** → **`Show Battery Voltage`** (NB-6LH runs roughly `4150 mV` full down to `3400 mV` empty).
  - If OSD elements overlap Canon text, go to **`OSD Parameters`** → **`OSD Layout Editor`** to reposition them with the directional pad.

---

### Feature 5: Edge Overlay (Panorama Alignment & Before/After Framing)

1. `<ALT>` → `MENU` → **`Edge Overlay`** → enable **`Enable Edge Overlay`**.
2. Take your first reference shot; CHDK keeps a translucent outline of the scene's edges on screen.
3. Pan the camera to align edges for panoramas or exact repeat framing.
4. Use **`Save Edge Overlay`** and **`Load Edge Overlay`** to reuse framing guides across sessions.

---

### Feature 6: Universal 12-bit DNG RAW

Even though the S120 has native Canon CR2, CHDK **DNG** lets you save 12-bit RAW inside modes or scripts where Canon normally blocks RAW, and DNG files open natively in mobile Lightroom, Darktable, and most editors without conversion:

1. `<ALT>` → `MENU` → **`RAW (digital negative)`**.
2. Enable **`Save RAW`**, **`DNG format`**, and **`'DNG' file extension`**.
3. **Tip**: Do **not** enable Canon native CR2 and CHDK DNG at the same time—it slows down write speeds and wastes space storing duplicate RAWs.

---

### Feature 7: Custom Composition Grids & USB Remote Shutter

- **Custom Grids**: `<ALT>` → `MENU` → **`OSD Parameters`** → **`Grid`** → load `.grd` overlays (Rule of Thirds, Golden Ratio, 2.35:1 cinema bars) from `CHDK/GRIDS/`.
- **USB Remote Shutter**: `<ALT>` → `MENU` → **`CHDK Settings`** → **`Remote Parameters`** → enable **`Enable Remote`**. Connect a simple 5V USB switch cable for vibration-free remote triggering.

---

## 4. FAQ: Can S120 CHDK Load Built-in LUTs for Live Color Preview?

**Short answer: No—CHDK cannot apply standard `.cube` 3D LUTs to the Live View stream—but you can achieve a very close workflow using Canon's hardware "My Colors" recipes + RAW!**

### Why True In-Camera 3D LUTs Aren't Possible on DIGIC 6 CHDK
- CHDK runs outside Canon's hardware ISP (Image Signal Processor). It can draw low-resolution OSD graphics on top of the screen, but it cannot intercept or run real-time 3D LUT color transforms inside the DIGIC 6 YUV Live View pipeline.

### The Best Practical Alternative ("Film Recipe + RAW" Workflow)
1. **Shoot RAW + JPEG** (Canon CR2 + JPEG, or CHDK DNG + JPEG).
2. **Use Canon's Hardware `My Colors`** (`FUNC.SET` → `My Colors`):
   - **Positive Film**: Punchy, slide-film-like contrast and saturation.
   - **Custom Color**: Fine-tune Contrast, Sharpness, Saturation, Red, Green, Blue, and Skin Tone directly in camera.
   - **B&W / Sepia**: Real-time monochrome composition preview.
3. **Add White Balance Shift (WB Shift)** in Canon's menu to warm up (Amber) or cool down (Green/Blue) the live preview—just like Fujifilm film recipes.
4. **Best of both worlds**: You get a zero-lag, hardware-rendered stylized preview on the S120 screen while keeping the untouched 12-bit **RAW / DNG** file to apply your exact `.cube` 3D LUTs later in post-processing.

---

## 5. Pitfalls to Avoid & S120-Specific Notes

1. **Forgetting to turn off Overrides**: The #1 cause of "my camera is broken / every photo is white!" Always enable `Disable Overrides on Startup` and watch for red override labels in the top-left corner.
2. **Pressing Shutter in `<ALT>` Mode Runs a Script**: Make sure the `<ALT>` badge is **not** visible before taking normal photos. If a script starts accidentally, press the shutter again to stop it.
3. **Avoid Enabling Both Canon CR2 and CHDK DNG Simultaneously**: Saves triple files (JPG + CR2 + DNG) and slows down shooting.
4. **Leave Dangerous `Debug Parameters` Alone**: Everyday users only ever need `Save ROM crash log` (`ROMLOG.LOG`) if troubleshooting.
5. **SD Card Lock Switch Habit**: Slide the switch to **Unlock** when reading/writing on a computer, and slide it back to **LOCK** before inserting it into the S120 so CHDK auto-boots.
6. **Current S120 `1.01a` Port Limitations**:
   - Extended CHDK video features (bitrate override, optical zoom unlock in video) are not enabled yet—use stock Canon controls for video.
   - DNG color matrices (`CAM_COLORMATRIX1/2`) currently use the sibling G16 1/1.7" CMOS baseline; minor tint differences vs. native CR2 are easy to tweak in post.
7. **If the Camera Freezes or Settings Get Messed Up**:
   - **Freeze**: Completely harmless to hardware—simply **remove and reinsert the battery**.
   - **Bad config**: Run `Reset Options to Default...` in the CHDK menu, or delete `CHDK/CCHDK4.CFG` on your computer for a clean slate.
