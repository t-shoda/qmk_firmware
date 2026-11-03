#include "quantum.h"
#include "pointing_device.h"
#include "paw3212.h"
#include "wait.h"
#include "print.h" // 先頭付近に追加

// --- キーボード側の config.h で定義されたピンを使用する設定 ---
#ifndef PAW3212_SCLK_PIN
#    define PAW3212_SCLK_PIN B1
#endif

#ifndef PAW3212_SDIO_PIN
#    define PAW3212_SDIO_PIN B2
#endif

// --- 2wire SPI 制御関数 ---

static inline void clock_high(void) {
    gpio_write_pin_high(PAW3212_SCLK_PIN);
    wait_us(1);
}

static inline void clock_low(void) {
    gpio_write_pin_low(PAW3212_SCLK_PIN);
    wait_us(1);
}

// 1バイト送信 (MSB First)
static void paw3212_write_byte(uint8_t data) {
    gpio_set_pin_output(PAW3212_SDIO_PIN);
    for (int i = 7; i >= 0; i--) {
        clock_low();
        if (data & (1 << i)) {
            gpio_write_pin_high(PAW3212_SDIO_PIN);
        } else {
            gpio_write_pin_low(PAW3212_SDIO_PIN);
        }
        clock_high();
    }
}

// 1バイト受信 (MSB First)
static uint8_t paw3212_read_byte(void) {
    uint8_t data = 0;
    gpio_set_pin_input(PAW3212_SDIO_PIN); // SDIOピンを入力モードに切替
    
    for (int i = 7; i >= 0; i--) {
        clock_low();
        clock_high();
        if (gpio_read_pin(PAW3212_SDIO_PIN)) {
            data |= (1 << i);
        }
    }
    return data;
}

// レジスタ読み出し (Read: Bit7 = 0)
static uint8_t paw3212_read_reg(uint8_t reg) {
    paw3212_write_byte(reg & 0x7F);
    wait_us(3); // トランザクション間ウェイト
    uint8_t val = paw3212_read_byte();
    return val;
}

// レジスタ書き込み (Write: Bit7 = 1)
static void paw3212_write_reg(uint8_t reg, uint8_t val) {
    paw3212_write_byte(reg | 0x80);
    paw3212_write_byte(val);
}

// --- Driver Core ---

void paw3212_init(void) {
	uprintf("--> paw3212_init() START\n");

    gpio_set_pin_output(PAW3212_SCLK_PIN);
    gpio_set_pin_output(PAW3212_SDIO_PIN);
    gpio_write_pin_high(PAW3212_SCLK_PIN);

    wait_ms(50); // センサースタートアップ

    // 接続確認 (Product ID 取得)
    uint8_t pid1 = paw3212_read_reg(PAW3212_PRODUCT_ID1);
    uint8_t pid2 = paw3212_read_reg(PAW3212_PRODUCT_ID2);

    // コンソールに通信結果を出力
    uprintf("--- PAW3212 Init Check ---\n");
    uprintf("PID1: 0x%02X (Expected: 0x30 or non-0xFF/0x00)\n", pid1);
    uprintf("PID2: 0x%02X\n", pid2);
    uprintf("---------------------------\n");

    // デフォルトCPI設定 (1200 CPI)
    paw3212_set_cpi(1200);
}

void paw3212_set_cpi(uint16_t cpi) {
    uint8_t config = paw3212_read_reg(PAW3212_CONFIGURATION);
    config &= 0xF8; // CPI領域クリア

    switch (cpi) {
        case 800:  config |= PAW3212_CPI_800;  break;
        case 1200: config |= PAW3212_CPI_1200; break;
        case 1600: config |= PAW3212_CPI_1600; break;
        case 2400: config |= PAW3212_CPI_2400; break;
        default:   config |= PAW3212_CPI_1200; break;
    }

    paw3212_write_reg(PAW3212_CONFIGURATION, config);
}

report_mouse_t paw3212_read(report_mouse_t mouse_report) {
    uint8_t motion = paw3212_read_reg(PAW3212_MOTION_STATUS);

    // Bit 7 が 1 のとき移動検知
    if (motion & 0x80) {
        int8_t delta_x = (int8_t)paw3212_read_reg(PAW3212_DELTA_X);
        int8_t delta_y = (int8_t)paw3212_read_reg(PAW3212_DELTA_Y);

        mouse_report.x = delta_x;
        mouse_report.y = delta_y;
    }

    return mouse_report;
}

// QMKのシステムから直接呼び出される初期化関数
void pointing_device_init(void) {
    uprintf("\n====================================\n");
    uprintf("--> pointing_device_init() CALLED!\n");
    uprintf("====================================\n");
    
    paw3212_init();
}

// QMKのメインループから呼び出されるタスク関数
bool pointing_device_task(void) {
    report_mouse_t mouse_report = pointing_device_get_report();

    // PAW3212からセンサーデータを取得
    mouse_report = paw3212_read(mouse_report);

    // keymap.c 側のユーザーフックを実行
    mouse_report = pointing_device_task_user(mouse_report);

    // ★重要: 移動データが存在する場合のみ、QMKシステムおよびOSへレポートを送信する
    if (mouse_report.x != 0 || mouse_report.y != 0 || mouse_report.buttons != 0) {
        pointing_device_send();
    }

    return true;
}