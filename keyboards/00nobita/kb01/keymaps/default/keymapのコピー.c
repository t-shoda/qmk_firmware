// Copyright 2023 QMK
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H
#include "print.h"

enum layer_names {
    _BL,
    _CL,
    _NL,
    _FL
};

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
  [_BL] = LAYOUT_base1(
  //,------------------------------------------------------.                                  ,--------------------------------------------.
       KC_ESC,    KC_1,    KC_2,    KC_3,    KC_4,    KC_5,                                       KC_1,    KC_7,    KC_8,    KC_9,    KC_0, KC_BSPC,\
  //---------+--------+--------+--------+--------+---------+--------                 ,-------+---------------------------------------------.
       KC_TAB,    KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,KC_LEFT_BRACKET,  KC_RIGHT_BRACKET,    KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,KC_QUOT,\
  //|--------+--------+--------+--------+--------+--------+--------|                 |-------+--------+--------+--------+--------+--------+--------|
      KC_LSFT,    KC_A,    KC_S,    KC_D,    KC_F,    KC_G,KC_MINUS,                 KC_EQUAL,    KC_H,    KC_J,    KC_K,    KC_L, KC_SCLN,KC_RIGHT_SHIFT,\
  //|--------+--------+--------+--------+--------+--------+--------|                 |-------+--------+--------+--------+--------+--------+--------|
                           KC_X,    KC_C,    KC_V,    KC_B,                                       KC_N,    KC_M, KC_COMM,  KC_DOT,\
  //|--------+--------+--------+--------+--------+--------+---------                 --------+--------+--------+--------+--------+--------+--------|
                  KC_Z,   KC_LEFT_CTRL,KC_LEFT_GUI,  KC_5, KC_ENTER,                  KC_BSPC,    KC_1, KC_RALT, KC_RCTL,          KC_SLSH
                              //`------------------------------------'               `------------------------------------'
  ),

  [_CL] = LAYOUT_base1(
  //,------------------------------------------------------.                                  ,--------------------------------------------.
      XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,                                    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
  //---------+--------+--------+--------+--------+---------+--------                 ,-------+---------------------------------------------.
      XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,                  XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
  //|--------+--------+--------+--------+--------+--------+--------|                 |-------+--------+--------+--------+--------+--------+--------|
      XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,                  XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
  //|--------+--------+--------+--------+--------+--------+--------|                 |-------+--------+--------+--------+--------+--------+--------|
                        XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,                                    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, 
  //|--------+--------+--------+--------+--------+--------+---------                 --------+--------+--------+--------+--------+--------+--------|
               XXXXXXX,          XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,                  XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,          XXXXXXX
                              //`------------------------------------'               `------------------------------------'
  ),

  [_NL] = LAYOUT_base1(
  //,------------------------------------------------------.                                  ,--------------------------------------------.
      XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,                                    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
  //---------+--------+--------+--------+--------+---------+--------                 ,-------+---------------------------------------------.
      XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,                  XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
  //|--------+--------+--------+--------+--------+--------+--------|                 |-------+--------+--------+--------+--------+--------+--------|
      XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,                  XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
  //|--------+--------+--------+--------+--------+--------+--------|                 |-------+--------+--------+--------+--------+--------+--------|
                        XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,                                    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, 
  //|--------+--------+--------+--------+--------+--------+---------                 --------+--------+--------+--------+--------+--------+--------|
               XXXXXXX,          XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,                  XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,          XXXXXXX
                              //`------------------------------------'               `------------------------------------'
  ),

  [_FL] = LAYOUT_base1(
  //,------------------------------------------------------.                                  ,--------------------------------------------.
      XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,                                    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
  //---------+--------+--------+--------+--------+---------+--------                 ,-------+---------------------------------------------.
      XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,                  XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
  //|--------+--------+--------+--------+--------+--------+--------|                 |-------+--------+--------+--------+--------+--------+--------|
      XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,                  XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
  //|--------+--------+--------+--------+--------+--------+--------|                 |-------+--------+--------+--------+--------+--------+--------|
                        XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,                                    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, 
  //|--------+--------+--------+--------+--------+--------+---------                 --------+--------+--------+--------+--------+--------+--------|
               XXXXXXX,          XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,                  XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,          XXXXXXX
                              //`------------------------------------'               `------------------------------------'
  ),
};


// 起動時に1回だけ実行される処理
void keyboard_post_init_user(void) {
    // デバッグ出力を有効化
    debug_enable = true;
    debug_matrix = true;

    uprintf("\n--- Trackball PAW3204 Test Start ---\n");

    // もしQMK標準のPointing Deviceドライバーを使っている場合
    // レジスタ0x00(Product ID)を読み出すデバッグテスト
    // (※お使いのPAW3204ライブラリの読み出し関数に合わせて変更してください)
    /*
    uint8_t pid = paw3204_read(0x00);
    uprintf("PAW3204 Product ID: 0x%02X (Expected: 0x30 or 0x31)\n", pid);
    */
}

// キーが押された時に実行される処理
bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (record->event.pressed) {
        // 何かキーが押されたらコンソールにログを強制出力
        uprintf("Key pressed! Console is working.\n");
    }
    return true;
}