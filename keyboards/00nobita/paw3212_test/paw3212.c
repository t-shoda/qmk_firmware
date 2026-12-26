#include "paw3212.h"
#include "gpio.h"
#include "wait.h"

#ifndef PAW3212_SCLK_PIN
#    define PAW3212_SCLK_PIN GP1
#endif

#ifndef PAW3212_SDIO_PIN
#    define PAW3212_SDIO_PIN GP0
#endif

// 公式データシート追加レジスタ
#define PAW3212_WRITE_PROTECT 0x09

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
    wait_us(1);
    for (int i = 7; i >= 0; i--) {
        clock_low();
        if (data & (1 << i)) {
            gpio_write_pin_high(PAW3212_SDIO_PIN);
        } else {
            gpio_write_pin_low(PAW3212_SDIO_PIN);
        }
        wait_us(1);
        clock_high();
    }
}

// 1バイト受信 (MSB First)
static uint8_t paw3212_read_byte(void) {
    uint8_t data = 0;
    gpio_set_pin_input(PAW3212_SDIO_PIN);
    wait_us(1);

    for (int i = 7; i >= 0; i--) {
        clock_low();
        wait_us(1);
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
    wait_us(5); // データシート規定 t_SRAD (min 4us) 確保
    uint8_t val = paw3212_read_byte();
    return val;
}

// レジスタ書き込み (Write: Bit7 = 1)
static void paw3212_write_reg(uint8_t reg, uint8_t val) {
    paw3212_write_byte(reg | 0x80);
    paw3212_write_byte(val);
    wait_us(5);
}

// --- Driver Core ---

void paw3212_init(void) {
    gpio_set_pin_output(PAW3212_SCLK_PIN);
    gpio_set_pin_output(PAW3212_SDIO_PIN);
    gpio_write_pin_high(PAW3212_SCLK_PIN);
    gpio_write_pin_high(PAW3212_SDIO_PIN);

    wait_ms(50); // パワーオンリセット待機

    // 2線式SPIポートの同期リセット
    clock_low();
    wait_us(5);
    clock_high();
    wait_ms(2);

    // ソフトウェアリセット
    paw3212_write_reg(PAW3212_OPERATION_MODE, 0x80);
    wait_ms(10);

    // 接続確認 (Product ID 取得)
    uint8_t pid1 = paw3212_read_reg(PAW3212_PRODUCT_ID1);
    uint8_t pid2 = paw3212_read_reg(PAW3212_PRODUCT_ID2);
    (void)pid1;
    (void)pid2;

    // デフォルトCPI設定 (1200 CPI)
    paw3212_set_cpi(1200);
}

void paw3212_set_cpi(uint16_t cpi) {
    // 書き込み保護解除 (0x5A)
    paw3212_write_reg(PAW3212_WRITE_PROTECT, 0x5A);

    uint8_t config = paw3212_read_reg(PAW3212_CONFIGURATION);
    config &= 0xF8; // 下位3ビットクリア

    switch (cpi) {
        case 800:  config |= PAW3212_CPI_800;  break;
        case 1200: config |= PAW3212_CPI_1200; break;
        case 1600: config |= PAW3212_CPI_1600; break;
        case 2400: config |= PAW3212_CPI_2400; break;
        default:   config |= PAW3212_CPI_1200; break;
    }

    paw3212_write_reg(PAW3212_CONFIGURATION, config);

    // 書き込み保護再有効化
    paw3212_write_reg(PAW3212_WRITE_PROTECT, 0x00);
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

// --- QMK Custom Pointing Device Driver フック ---

bool pointing_device_driver_init(void) {
    paw3212_init();
    return true;
}

report_mouse_t pointing_device_driver_get_report(report_mouse_t mouse_report) {
    return paw3212_read(mouse_report);
}

uint16_t pointing_device_driver_get_cpi(void) {
    uint8_t config = paw3212_read_reg(PAW3212_CONFIGURATION) & 0x07;
    switch (config) {
        case PAW3212_CPI_800:  return 800;
        case PAW3212_CPI_1200: return 1200;
        case PAW3212_CPI_1600: return 1600;
        case PAW3212_CPI_2400: return 2400;
        default:               return 1200;
    }
}

void pointing_device_driver_set_cpi(uint16_t cpi) {
    paw3212_set_cpi(cpi);
}