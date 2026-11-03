// Copyright 2023 QMK
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    /* ベースレイヤー (0)
     * LT(レイヤー番号, 単押し時のキー) を直接配置
     */
    [0] = LAYOUT(
        KC_TAB,  KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,                                 KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,    KC_EQL, 
        KC_LSFT, KC_A,    KC_S,    KC_D,    KC_F,    KC_G,    MO(3),             KC_NO,    KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN, KC_RSFT,
        KC_LNG2, KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,                                 KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH, KC_LNG1, 
        KC_LCTL, KC_LOPT,                          KC_SPC,   KC_ENT,           KC_BSPC, KC_LBRC,                               KC_RBRC, KC_RCTL
    ),
    
    /* レイヤー 1 - 左親指ホールド (Space単押し) */
    [1] = LAYOUT(
        _______, KC_EXLM, KC_AT,   KC_HASH, KC_DLR,  KC_AMPR,                             KC_P7,   KC_P8,   KC_P9,   KC_P0,   KC_PMNS, _______, 
        _______, KC_PIPE, KC_AMPR, KC_ASTR, KC_LPRN, KC_RPRN, _______,           _______, KC_P4,   KC_P5,   KC_P6,   KC_PPLS, KC_PAST, _______, 
        _______, KC_TILD, KC_GRV,  KC_MINS, KC_UNDS, KC_PLUS,                             KC_P1,   KC_P2,   KC_P3,   KC_PDOT, KC_PSLS, _______, 
        _______, _______,                           _______, _______,             KC_DEL,  _______,                           _______, _______
    ),   
    
    /* レイヤー 2 - 右親指ホールド (Enter単押し) */
    [2] = LAYOUT(
        _______, KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,                               KC_HOME, KC_PGDN, KC_PGUP, KC_END,  _______, _______, 
        _______, KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10,  _______,           _______, KC_LEFT, KC_DOWN, KC_UP,   KC_RGHT, _______, _______, 
        _______, KC_F11,  KC_F12,  _______, _______, _______,                             _______, _______, _______, _______, _______, _______, 
        _______, _______,                           _______, _______,             _______, _______,                           _______, _______
    ),      
    
    /* レイヤー 3 - 左内側キーホールド */
    [3] = LAYOUT(
        QK_BOOT, _______, _______, _______, _______, _______,                             _______, KC_MPRV, KC_MNXT, _______, _______, _______, 
        _______, _______, _______, _______, _______, _______, _______,           _______, KC_MUTE, KC_VOLD, KC_VOLU, KC_MPLY, _______, _______, 
        _______, _______, _______, _______, _______, _______,                             _______, _______, _______, _______, _______, _______, 
        _______, _______,                           _______, _______,             _______, _______,                           _______, _______
    )  
};


#ifdef OLED_ENABLE
bool oled_task_user(void) {
    // キーボードの状態などを表示（例: テキスト表示）
    oled_write_ln("RP2040 Keyboard", false);
    
    // 現在のレイヤー状態を表示
    oled_write("Layer: ", false);
    switch (get_highest_layer(layer_state)) {
        case 0:
            oled_write_ln("Default", false);
            break;
        case 1:
            oled_write_ln("Lower", false);
            break;
        case 2:
            oled_write_ln("Raise", false);
            break;
        default:
            oled_write_ln("Unknown", false);
    }
    return false;
}
#endif

#if defined(ENCODER_MAP_ENABLE)
// [X] という明示的なインデックス定義を完全に排除し、フラットな4行の配列構成に変更
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    { ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(KC_PGDN, KC_PGUP) }, // レイヤー0: [左] 音量 [右] 画面スクロール
    { ENCODER_CCW_CW(_______, _______), ENCODER_CCW_CW(_______, _______) }, // レイヤー1
    { ENCODER_CCW_CW(_______, _______), ENCODER_CCW_CW(_______, _______) }, // レイヤー2
    { ENCODER_CCW_CW(_______, _______), ENCODER_CCW_CW(_______, _______) }  // レイヤー3
};
#endif