// Copyright 2023 QMK
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H

// 1. レイヤーの定義（4つ）
enum layer_number {
    _BASE = 0,
    _CHAR = 1,
    _NUM  = 2,
    _ADJ  = 3
};


const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [_BASE] = LAYOUT(
  //|-------------------------------------------------------------------------------------------------------------------------------|
      KC_ESC,    KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,                     KC_Y,    KC_U,    KC_I,    KC_O,   KC_P,  KC_BSPC,
  //|-------------------------------------------------------|                 |-----------------------------------------------------|
      KC_TAB,    KC_A,    KC_S,    KC_D,    KC_F,    KC_G,                     KC_H,    KC_J,    KC_K,    KC_L, KC_SCLN, KC_QUOT,
  //|-------------------------------------------------------|                 |-----------------------------------------------------|
      KC_LSFT,   KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,                     KC_N,    KC_M, KC_COMM,  KC_DOT, KC_SLSH, KC_RSFT,
  //|-------------------------------------------------------|                 |-----------------------------------------------------|
                       KC_LSFT, KC_LGUI, KC_LNG1,  KC_SPC,   MS_BTN3, MS_BTN3, KC_ENT, KC_LNG2, KC_BSPC,  KC_ESC
  //|-------------------------------------------------------------------------------------------------------------------------------|
    ),
    
    [_CHAR] = LAYOUT(
  //|-----------------------------------------------------------------------------------------------------------------------------------|
      XXXXXXX, XXXXXXX,  XXXXXXX, XXXXXXX,XXXXXXX, XXXXXXX,                        XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
  //|-------------------------------------------------------|                     |-----------------------------------------------------|
      XXXXXXX, XXXXXXX,  XXXXXXX, XXXXXXX,XXXXXXX, XXXXXXX,                        XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
  //|-------------------------------------------------------|                     |-----------------------------------------------------|
      XXXXXXX, XXXXXXX,  XXXXXXX, XXXXXXX,XXXXXXX, XXXXXXX,                        XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
  //|-------------------------------------------------------|                     |-----------------------------------------------------|
                         XXXXXXX, XXXXXXX,XXXXXXX, XXXXXXX,   XXXXXXX,  XXXXXXX,   XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX
  //|-----------------------------------------------------------------------------------------------------------------------------------|
    ),
    
    [_NUM] = LAYOUT(
  //|-----------------------------------------------------------------------------------------------------------------------------------|
      XXXXXXX, XXXXXXX,  XXXXXXX, XXXXXXX,XXXXXXX, XXXXXXX,                        XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
  //|-------------------------------------------------------|                     |-----------------------------------------------------|
      XXXXXXX, XXXXXXX,  XXXXXXX, XXXXXXX,XXXXXXX, XXXXXXX,                        XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
  //|-------------------------------------------------------|                     |-----------------------------------------------------|
      XXXXXXX, XXXXXXX,  XXXXXXX, XXXXXXX,XXXXXXX, XXXXXXX,                        XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
  //|-------------------------------------------------------|                     |-----------------------------------------------------|
                         XXXXXXX, XXXXXXX,XXXXXXX, XXXXXXX,   XXXXXXX,  XXXXXXX,   XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX
  //|-----------------------------------------------------------------------------------------------------------------------------------|
    ),
    
    [_ADJ] = LAYOUT(
  //|-----------------------------------------------------------------------------------------------------------------------------------|
      XXXXXXX, XXXXXXX,  XXXXXXX, XXXXXXX,XXXXXXX, XXXXXXX,                        XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
  //|-------------------------------------------------------|                     |-----------------------------------------------------|
      XXXXXXX, XXXXXXX,  XXXXXXX, XXXXXXX,XXXXXXX, XXXXXXX,                        XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
  //|-------------------------------------------------------|                     |-----------------------------------------------------|
      XXXXXXX, XXXXXXX,  XXXXXXX, XXXXXXX,XXXXXXX, XXXXXXX,                        XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
  //|-------------------------------------------------------|                     |-----------------------------------------------------|
                         XXXXXXX, XXXXXXX,XXXXXXX, XXXXXXX,   XXXXXXX,  XXXXXXX,   XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX
  //|-----------------------------------------------------------------------------------------------------------------------------------|
    )
};


#if defined(ENCODER_MAP_ENABLE)
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][2] = {
    [0] =   { ENCODER_CCW_CW(KC_PAGE_UP, KC_PAGE_DOWN), ENCODER_CCW_CW(KC_VOLD, KC_VOLU)  },
    [1] =   { ENCODER_CCW_CW(KC_PAGE_UP, KC_PAGE_DOWN), ENCODER_CCW_CW(KC_VOLD, KC_VOLU)  },
    [2] =   { ENCODER_CCW_CW(KC_PAGE_UP, KC_PAGE_DOWN), ENCODER_CCW_CW(KC_VOLD, KC_VOLU)  },
    [3] =   { ENCODER_CCW_CW(KC_PAGE_UP, KC_PAGE_DOWN), ENCODER_CCW_CW(KC_VOLD, KC_VOLU)  }
    //                  Encoder 1                                     Encoder 2
};
#endif

// 3. レイヤー変化時の処理（LEDカラー切り替え）
layer_state_t layer_state_set_user(layer_state_t state) {
    switch (get_highest_layer(state)) {
    case _CHAR:
        rgblight_sethsv_range(HSV_BLUE, 0, 4);   // _CHAR: 青色
        break;
    case _NUM:
        rgblight_sethsv_range(HSV_RED, 0, 4);    // _NUM: 赤色
        break;
    case _ADJ:
        rgblight_sethsv_range(HSV_GREEN, 0, 4);  // _ADJ: 緑色
        break;
    default: // _BASE
        rgblight_sethsv_range(0, 0, 0, 0, 4);   // _BASE: 消灯
        break;
    }
    return state;
}

// 4. OLED表示の制御処理
#ifdef OLED_ENABLE
// 1. OLEDの回転指定 (反時計回り90度 = OLED_ROTATION_270)
oled_rotation_t oled_init_user(oled_rotation_t rotation) {
    return OLED_ROTATION_270; 
}

// 2. OLED表示処理 (縦向き用レイアウト)
bool oled_task_user(void) {
    // --------------------------------------------------
    // レイヤー表示
    // --------------------------------------------------
    oled_write_P(PSTR("LAYER\n"), false);
    switch (get_highest_layer(layer_state)) {
        case _BASE:
            oled_write_P(PSTR("BASE \n"), false);
            break;
        case _CHAR:
            oled_write_P(PSTR("CHAR \n"), false);
            break;
        case _NUM:
            oled_write_P(PSTR("NUM  \n"), false);
            break;
        case _ADJ:
            oled_write_P(PSTR("ADJ  \n"), false);
            break;
        default:
            oled_write_P(PSTR("UNDEF\n"), false);
            break;
    }

    oled_write_P(PSTR("\n"), false); // 空行

    // --------------------------------------------------
    // ロック状態 (Caps Lock / Num Lock / Scroll Lock) 表示
    // --------------------------------------------------
    led_t led_state = host_keyboard_led_state();

    // Caps Lock 状態
    if (led_state.caps_lock) {
        oled_write_P(PSTR("CAPS \n"), true);  // ハイライト表示
    } else {
        oled_write_P(PSTR("caps \n"), false);
    }

    // Num Lock 状態
    if (led_state.num_lock) {
        oled_write_P(PSTR("NUM  \n"), true);  // ハイライト表示
    } else {
        oled_write_P(PSTR("num  \n"), false);
    }

    // Scroll Lock 状態
    if (led_state.scroll_lock) {
        oled_write_P(PSTR("SCRL \n"), true);  // ハイライト表示
    } else {
        oled_write_P(PSTR("scrl \n"), false);
    }

    return false;
}
#endif

// キーボード起動完了時に自動実行される初期化処理
void keyboard_post_init_user(void) {
    // 起動直後に LED を消灯状態（BASEレイヤーと同じ状態）にする
    rgblight_sethsv_range(0, 0, 0, 0, 4);
}