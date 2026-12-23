#pragma once

// Bootmagic Lite: [0, 0] (左上) キーを押しながらUSB接続で書き込みモードへ入る
#define BOOTMAGIC_ROW 0
#define BOOTMAGIC_COLUMN 0

// ダブルタップリセット: リセットピン(RUN)を2回素早くGNDに落とす(またはリセットボタン2回押し)で書き込みモードへ入る
#define RP2040_BOOTLOADER_DOUBLE_TAP_RESET
#define RP2040_BOOTLOADER_DOUBLE_TAP_RESET_TIMEOUT 500U // 2回押しの受付時間(ミリ秒

// LEDの初期設定（固定点灯・緑・明るさ約10%）
#define RGBLIGHT_DEFAULT_MODE RGBLIGHT_MODE_STATIC_LIGHT
#define RGBLIGHT_DEFAULT_HUE 85   // 緑 (0=赤, 85=緑, 170=青)
#define RGBLIGHT_DEFAULT_SAT 255  // 彩度 最大
#define RGBLIGHT_DEFAULT_VAL 25   // 明るさ 約10% (255の10% ≒ 25)

// レイヤー連動LED (RGBLIGHT_LAYERS) の有効化
#define RGBLIGHT_LAYERS
#define RGBLIGHT_LAYERS_OVERRIDE_RGB_OFF // RGB自体がOFFでもレイヤー色だけは光らせる
