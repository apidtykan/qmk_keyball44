# Keyball44: Firmware Guide

This guide is for the new owner of this Keyball44. It covers how to use the keyboard, what is custom in its firmware, and how to update or change the firmware on **Windows, macOS or Linux**.

- **Source code:** https://github.com/spavlyuk80/qmk_firmware, branch **`keyball44-serg`**
- **Ready-made firmware file:** [`firmware/keyball44_default.uf2`](https://github.com/spavlyuk80/qmk_firmware/raw/keyball44-serg/firmware/keyball44_default.uf2)

---

## 0. Quick start

1. Connect the two halves with the TRRS cable, then plug USB into **either** half (usually the left). No drivers are needed on any OS.
   - macOS may open *Keyboard Setup Assistant*. You can follow it or just close it.
2. The keyboard came with an earlier build of this firmware. The ready-made file above only adds a fix: on the old build, setting the scroll speed (ScrDiv) to 12 or higher breaks scrolling, and values above 7 aren't remembered after a restart. Updating (§4) is a simple file copy and recommended, but optional. You only need §5 if you want to change the layout.
3. Learn the layers in §2. The most important ones: **hold Space** for arrows and mouse clicks, **hold Enter** for numbers and symbols, **hold the bottom-left key** to turn the trackball into a scroll wheel.

> ⚠️ **Always unplug USB before connecting or disconnecting the TRRS cable.** Hot-plugging it can damage the controllers.

---

## 1. Hardware

| | |
|---|---|
| Keyboard | Keyball44: split, 44 keys, trackball |
| Controllers | RP2040-based Pro Micro–style board (Sea Picro), one per half |
| Trackball sensor | PMW3360, **right** half |
| Extras | OLED display, RGB underglow (30 LEDs per side) |
| Firmware | QMK, based on the HolyKeebs RP2040 Keyball port and Yowkees Keyball library v1.3.2 |

Both halves run the **same** firmware file. Each half detects whether it is the left or right side from its wiring, and the half with USB plugged in acts as the main one.

---

## 2. Keymap

A blank key means "same as the base layer". The bottom line of each diagram is the thumb keys. On the right half the trackball sits between the two inner thumb keys and the far-right key.

### Layer 0 — Base

```
  Esc      Q       W       E       R       T     │    Y       U       I       O       P       -    
  Tab      A       S       D       F       G     │    H       J       K       L       ;      " '   
hold:L3    Z       X       C       V       B     │    N       M       ,       .       /       =    
        Alt/Opt   Ctrl   Shift   Spc/L1 Win/Cmd  │   Bksp   Ent/L2          (ball)          Shift  
```

### Layer 1 — Nav / F-keys / Mouse

```
   `       F1      F2      F3      F4      F5    │    F6      F7      F8      F9     F10     F11   
                           Up    Enter    Del    │   PgUp   LClick    Up    RClick   Home    F12   
                  Left    Down   Right    Bksp   │   PgDn    Left    Down   Right    End           
                                 (held)          │   Del                    (ball)                 
```

### Layer 2 — Numbers / Symbols

```
   `       1       2       3       4       5     │    6       7       8       9       0       -    
   §       !       @       #       $       %     │    ^       &       *       (       )       _    
   ±       =       +       \       [       ]     │    {       }       |                            
                                                 │          (held)          (ball)                 
```

### Layer 3 — Trackball / Media / System  (ball = scroll)

```
         AML_TO  AML+50  AML-50                  │   Prev    Play    Next    Mute    Vol-    Vol+  
 SnapV   SnapH   SnapFr                 ScrDiv+  │                                                 
 (held)                                 ScrDiv-  │  CPI-1K CPI-100 CPI+100  CPI+1K           SAVE  
          BOOT   KB_RST                          │                          (ball)           BOOT  
```


### Getting to each layer

| Layer | How |
|---|---|
| 1: Navigation / F-keys / Mouse | **Hold Space.** Also turns on automatically for a moment when you move the trackball, if *auto-mouse* is enabled (see §3). |
| 2: Numbers / Symbols | **Hold Enter** (right thumb) |
| 3: Trackball settings / Media / System | **Hold the bottom-left key** (left of Z). Tapping it does nothing. **While it's held, the trackball scrolls.** |

### Things that may surprise you

- **The quote key is swapped**: tapping it types `"`, and Shift + tap types `'`.
- **Arrows on both hands (layer 1)**: on the left, D is ↑ and X C V are ← ↓ →. On the right, K is ↑ and M , . are ← ↓ →. **J = left click, L = right click.**
- **OS key names**: *Win/Cmd* is the GUI key, so Cmd on macOS, the Windows key on Windows and Super on Linux. *Alt/Opt* is Option on macOS.
- **`§` and `±` on layer 2** are the "ISO extra key" (`KC_NUBS`). What they type depends on the keyboard layout set in your OS; on a US layout they often type `\` or `` ` ``.
- **Media keys** (layer 3) work on all three OSes.

### Layer 3 keys

| Key | Does |
|---|---|
| AML_TO | Turn *auto-mouse* on or off (layer 1 turns on when you move the ball) |
| AML+50 / AML-50 | Auto-mouse timeout ±50 ms (range 100–1000 ms) |
| SnapV / SnapH / SnapFr | Scroll locked to vertical / horizontal / free |
| ScrDiv+ / ScrDiv- | Scroll **slower** / **faster** (range 1–15, default 5) |
| CPI ±100 / ±1K | Pointer speed (default 500, max 3000) |
| **SAVE** | **Store the trackball settings permanently** (see §3) |
| KB_RST | Reset trackball settings to defaults. Press SAVE afterwards to keep the reset. |
| BOOT | Put the half that has USB plugged in into firmware-update mode (§4) |
| Prev / Play / Next / Mute / Vol- / Vol+ | Media keys |

---

## 3. Trackball settings (no computer setup needed)

You can tune pointer speed, scroll speed and auto-mouse directly on the keyboard:

1. Hold the bottom-left key (layer 3).
2. Press the CPI, ScrDiv or AML keys until it feels right. The OLED shows the current values; a scroll speed of 10–15 shows as `A`–`F`.
3. Press **SAVE** while still on layer 3.

Things to know:
- **The previous owner's settings are still saved on the keyboard.** To start fresh: hold layer 3, press **KB_RST**, then **SAVE**.
- **Auto-mouse is off after a reset.** Turn it on with AML_TO, then SAVE.
- **Settings are stored in the half that USB is plugged into.** If you move the cable to the other half, you get that half's settings (or the defaults).
- If scrolling feels too fast or too slow on your OS, adjust ScrDiv. Each step doubles or halves the speed.

---

## 4. Updating the firmware (Windows, macOS, Linux)

RP2040 boards update by **copying a file to a USB drive**, so you don't need special software.

### 4.1 Get the firmware file

- **Ready-made:** download [`keyball44_default.uf2`](https://github.com/spavlyuk80/qmk_firmware/raw/keyball44-serg/firmware/keyball44_default.uf2), or
- **Build it yourself** (§5) if you changed something.

The same file goes on **both halves**.

### 4.2 Put a half into update mode

Use any one of these:
1. **Double-tap the reset button** on that half, within 1 second.
2. **From the keyboard:** hold the bottom-left key (layer 3) and press **BOOT** (the leftmost thumb key, or the far-right thumb key). This only affects the half that has USB plugged in.
3. **Hold the BOOT button on the controller** while plugging in USB.

A new USB drive called **`RPI-RP2`** appears:

| OS | Where it shows up |
|---|---|
| Windows | A new drive letter in File Explorer |
| macOS | Finder sidebar / `/Volumes/RPI-RP2` |
| Linux | Usually auto-mounted at `/media/<you>/RPI-RP2` or `/run/media/<you>/RPI-RP2`. If not, mount it from your file manager. |

### 4.3 Copy the file

Drag `keyball44_default.uf2` onto the `RPI-RP2` drive. The half reboots by itself after a second or two and the drive disappears.

- macOS and Windows may complain that the disk "wasn't ejected properly". This is normal; ignore it.
- From a terminal on macOS: `cp -X keyball44_default.uf2 /Volumes/RPI-RP2/`

### 4.4 Do both halves

1. Flash the half that has USB plugged in (steps 4.2 and 4.3).
2. **Unplug USB.** Plug it into the **other** half. Flash that half the same way.
3. Plug USB back into the half you normally use.

---

## 5. Building the firmware yourself

You only need this to change the layout or the code. It takes about 15 minutes the first time.

### 5.1 Install QMK

| OS | How |
|---|---|
| **Windows** | Install **QMK MSYS** from https://msys.qmk.fm/ and run every command below in the *QMK MSYS* terminal it adds. |
| **macOS / Linux** | In a terminal: `curl -fsSL https://install.qmk.fm \| sh` |

Official guide, if anything differs: https://docs.qmk.fm/newbs_getting_started

### 5.2 Get this code

```bash
qmk setup spavlyuk80/qmk_firmware -b keyball44-serg -H ~/qmk_keyball
```

This downloads this fork into `~/qmk_keyball` and checks your tools. Answer **y** to the prompts. On Linux it may offer to install *udev rules*; say yes.

### 5.3 Build

```bash
cd ~/qmk_keyball
qmk compile -kb keyball/keyball44 -km default
```

The result is **`keyball_keyball44_default.uf2`** in `~/qmk_keyball`. Flash it as in §4.

Shortcuts:
- `./build_keyball.sh` runs the same build. It works in QMK MSYS, macOS and Linux.
- `qmk flash -kb keyball/keyball44 -km default` builds, waits for the `RPI-RP2` drive, and copies the file for you. Put the half into update mode when it says it is waiting.
- If a build behaves strangely after big edits, run `qmk clean` and build again.

---

## 6. Changing things

All paths are relative to the repo folder (`~/qmk_keyball`).

### Where things are

| File | What it controls |
|---|---|
| **`keyboards/keyball/keyball44/keymaps/default/keymap.c`** | **The layout** (the 4 layers in §2), the quote swap, scroll on layer 3, OLED contents |
| **`keyboards/keyball/keyball44/keymaps/default/config.h`** | **Trackball and scroll feel**, auto-mouse layer |
| `keyboards/keyball/keyball44/keymaps/default/rules.mk` | Features on: RGB, OLED, key overrides |
| `keyboards/keyball/keyball44/config.h` | Pins, key matrix, debounce (3 ms), RGB LED count |
| `keyboards/keyball/config.h` | Trackball pins, trackball on right, sensor rotation, double-tap reset |
| `keyboards/keyball/keyball44/keyboard.json` | Chip (RP2040), USB IDs, physical layouts |
| `keyboards/keyball/lib/keyball/keyball.c` / `.h` | Keyball library: trackball, scroll, OLED, SAVE |

### Common edits

| I want to… | Do this |
|---|---|
| Change a key | Edit the matching `[layer] = LAYOUT_right_ball(...)` block in `keymap.c`. Each row is 6 left keys then 6 right keys; the last row is 5 left thumb keys, 2 right thumb keys, then the far-right key. Keycode list: https://docs.qmk.fm/keycodes (there is also `KEYCODES.md` in the repo). |
| Change default scroll speed | `KEYBALL_SCROLL_DIV_DEFAULT` (1–15) or `KEYBALL_SCROLL_EXTRA_DIV` in `keymaps/default/config.h` |
| Make scroll less jumpy | Lower `KEYBALL_SCROLL_MAX_PER_REPORT` or `KEYBALL_SCROLL_ACCEL_EXPONENT` |
| Add pointer acceleration | Raise `KEYBALL_POINTER_ACCEL_EXPONENT` above 100 (e.g. 120) |
| Fix keys repeating / chattering | Raise `DEBOUNCE` in `keyboards/keyball/keyball44/config.h` |
| Turn off RGB | `RGBLIGHT_ENABLE = no` in `keymaps/default/rules.mk` |
| Fix trackball direction | `POINTING_DEVICE_ROTATION_*` / `POINTING_DEVICE_INVERT_*` in `keyboards/keyball/config.h` |
| Keep the original and try your own | Copy `keymaps/default` to `keymaps/mine`, edit it, build with `-km mine` |

Then build (§5) and flash both halves (§4).

### Trackball and scroll settings (`keymaps/default/config.h`)

**Pointer:** sensor movement → acceleration curve → cursor. It is currently linear (no acceleration).

**Scroll:** sensor movement is added up until it reaches a threshold (so slow rolls still scroll), then divided, put through a curve that tames fast flicks, and capped per update. It is then sent as smooth high-resolution scrolling.

| Setting | Value | Meaning |
|---|---|---|
| `KEYBALL_SCROLL_DIV_DEFAULT` | 5 | Starting scroll speed. Each +1 halves the speed. |
| `KEYBALL_SCROLL_EXTRA_DIV` | 16 | Extra fixed slowdown for scrolling |
| `KEYBALL_SCROLL_MAX_PER_REPORT` | 2 | Maximum scroll steps per update; low = line by line, no jumps |
| `KEYBALL_SCROLL_ACCEL_EXPONENT` | 78 | Below 100 = fast flicks scroll less than linear |
| `KEYBALL_SCROLL_ACCEL_SCALE` | 100 | Overall scroll multiplier (100 = 1.0) |
| `KEYBALL_POINTER_ACCEL_EXPONENT` / `_SCALE` | 100 / 100 | Pointer curve; 100 = linear |
| `POINTING_DEVICE_HIRES_SCROLL_ENABLE` | on | Smooth (fine-grained) scrolling |
| `POINTING_DEVICE_AUTO_MOUSE_ENABLE`, `AUTO_MOUSE_DEFAULT_LAYER 1` | on | Moving the ball turns on layer 1 (clicks on J / L) |

---

## 7. What's custom compared with stock Keyball firmware

- **Layout:** the 4-layer keymap in §2, the swapped quote key, and auto-scroll while layer 3 is held.
- **Scroll:** motion accumulation (slow rolls still scroll), an extra divider, a flick-taming curve, a per-update cap, and smooth high-resolution scroll.
- **Pointer:** optional acceleration curve (set to linear).
- **Scroll speed range:** 1–15 instead of 1–7, and all of it can be saved.
- **Debounce:** 3 ms instead of 5 ms.
- **Ported** to current QMK (0.31.x) on the RP2040 controller.
- **Other keyboards removed:** this fork only contains `keyboards/keyball/`. Use it only for the Keyball.

---

## 8. Known limitations

- **Only the `default` keymap is maintained.** The `via`, `test` and `develop` keymaps in the same folder come from upstream and are not kept up to date. `via` does not build.
- **No VIA or Vial support.** Remapping keys means editing `keymap.c` and rebuilding.
- The ChibiOS and pico-sdk libraries are pinned to versions that are known to build this firmware. Leave them as they are unless you plan to re-test everything.

---

## 9. Troubleshooting

| Problem | Try |
|---|---|
| No `RPI-RP2` drive appears | Double-tap reset faster, or hold BOOT while plugging in. Try another USB-C cable, since some cables only charge. |
| One half or the trackball doesn't work | Unplug USB, reseat the TRRS cable, and plug back in. Flash **both** halves with the same file. |
| Not recognised after the computer wakes up | Wait a few seconds; it recovers by itself. If not, replug USB. |
| Scroll too fast, slow or weird | On layer 3, use ScrDiv+/-, or press KB_RST then SAVE. |
| Settings don't stick | Press SAVE after adjusting, and keep USB on the same half. |
| A layer seems stuck | Tap the layer key again. Auto-mouse turns off layer 1 after its timeout (default 650 ms). |
| Build fails | Make sure you're on branch `keyball44-serg` (`git branch`), run `qmk clean`, then `qmk setup` again to check your tools. |
