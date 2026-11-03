#pragma once

#define MATRIX_ROWS 1
#define MATRIX_COLS 1

// PAW3204(MX8650)のピン指定（使用するRP2040のGPIOに変更してください）
#define PAW3204_SCLK_PIN GP2
#define PAW3204_SDIO_PIN GP3

//PAW3212
//#define PAW3212_SCLK_PIN GP2
//#define PAW3212_SDIO_PIN GP3


// カーソル速度（CPI）設定 (PAW3204のデフォルト値などに応じて調整)
#define POINTING_DEVICE_CPI 1000

// 軸の反転・入れ替え (必要な場合のみコメントアウトを解除)
// #define POINTING_DEVICE_INVERT_X   // X軸を反転
// #define POINTING_DEVICE_INVERT_Y   // Y軸を反転
// #define POINTING_DEVICE_ROTATION_90 // 90度回転 (センサーの取り付け向きに合わせる)