/*
This is the c configuration file for the keymap

Copyright 2022 @Yowkees
Copyright 2022 MURAOKA Taro (aka KoRoN, @kaoriya)

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 2 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

#pragma once

#ifdef RGBLIGHT_ENABLE
#    define RGBLIGHT_EFFECT_BREATHING
#    define RGBLIGHT_EFFECT_RAINBOW_MOOD
#    define RGBLIGHT_EFFECT_RAINBOW_SWIRL
#    define RGBLIGHT_EFFECT_SNAKE
#    define RGBLIGHT_EFFECT_KNIGHT
#    define RGBLIGHT_EFFECT_CHRISTMAS
#    define RGBLIGHT_EFFECT_STATIC_GRADIENT
#    define RGBLIGHT_EFFECT_RGB_TEST
#    define RGBLIGHT_EFFECT_ALTERNATING
#    define RGBLIGHT_EFFECT_TWINKLE
#endif

#define TAP_CODE_DELAY 5

// Scroll: higher = slower. Full finger ≈ 1 page, ~5 mm ≈ several lines. Tune with SCRL_DVI/SCRL_DVD + KBC_SAVE.
#define KEYBALL_SCROLL_DIV_DEFAULT 5
#define KEYBALL_SCROLL_EXTRA_DIV 16

// Scroll smoothing: cap 2 = line-by-line in editors (small steps per report). Sub-linear exponent compresses fast flicks.
#define KEYBALL_SCROLL_MAX_PER_REPORT 2
#define KEYBALL_SCROLL_ACCEL_EXPONENT 78
#define KEYBALL_SCROLL_ACCEL_SCALE 100

// Pointer: linear (100).
#define KEYBALL_POINTER_ACCEL_EXPONENT 100
#define KEYBALL_POINTER_ACCEL_SCALE 100

// High-resolution scroll: macOS (and others) interpret wheel as smooth scroll (1/120 tick).
// Makes trackball scroll feel proper on Mac instead of stepped.
#define POINTING_DEVICE_HIRES_SCROLL_ENABLE

#define POINTING_DEVICE_AUTO_MOUSE_ENABLE
#define AUTO_MOUSE_DEFAULT_LAYER 1
