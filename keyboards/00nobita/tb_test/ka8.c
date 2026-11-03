#include "quantum.h"
#include "pointing_device.h"
#include "ka8.h"
#include "wait.h"
#include "print.h"

#ifndef PAW3204_SCLK_PIN
#    define PAW3204_SCLK_PIN GP2
#endif

#ifndef PAW3204_SDIO_PIN
#    define PAW3204_SDIO_PIN GP3
#endif

// --- 2wire SPI 通信関数 ---

static inline void clock_high(void) {
    gpio_write_pin_high(PAW3204_SCLK_PIN);
    wait_us(1);
}

static inline void clock_low(void) {
    gpio_write_pin_low(PAW3204_SCLK_PIN);
    wait_us(1);
}

static void paw3204_write_byte(uint8_t data) {
    gpio_set_pin_output(PAW3204_SDIO_PIN);
    for (int i = 7; i >= 0; i--) {
        clock_low();
        if (data & (1 << i)) {
            gpio_write_pin_high(PAW3204_SDIO_PIN);
        } else {
            gpio_write_pin_low(PAW3204_SDIO_PIN);
        }
        clock_high();
    }
}

static uint8_t paw3204_read_byte(void) {
    uint8_t data = 0;
    gpio_set_pin_input(PAW3204_SDIO_PIN);

    for (int i = 7; i >= 0; i--) {
        clock_low();
        clock_high();
        if (gpio_read_pin(PAW3204_SDIO_PIN)) {
            data |= (1 << i);
        }
    }
    return data;
}

static uint8_t paw3204_read_reg(uint8_t reg) {
    paw3204_write_byte(reg & 0x7F);
    wait_us(3);
    return paw3204_read_byte();
}

void paw3204_init(void) {
    uprintf("\n--> paw3204_init START\n");

    gpio_set_pin_output(PAW3204_SCLK_PIN);
    gpio_set_pin_output(PAW3204_SDIO_PIN);
    gpio_write_pin_high(PAW3204_SCLK_PIN);

    wait_ms(50); // センサースタートアップ

    uint8_t pid1 = paw3204_read_reg(PAW3204_PRODUCT_ID1);
    uint8_t pid2 = paw3204_read_reg(PAW3204_PRODUCT_ID2);

    uprintf("--- PAW3204 Init Check ---\n");
    uprintf("PID1: 0x%02X, PID2: 0x%02X\n", pid1, pid2);
    uprintf("---------------------------\n");
}

report_mouse_t paw3204_read(report_mouse_t mouse_report) {
    uint8_t motion = paw3204_read_reg(PAW3204_MOTION_STATUS);

    // Bit 7 が 1 のとき移動検知
    if (motion & 0x80) {
        int8_t delta_x = (int8_t)paw3204_read_reg(PAW3204_DELTA_X);
        int8_t delta_y = (int8_t)paw3204_read_reg(PAW3204_DELTA_Y);

        mouse_report.x = delta_x;
        mouse_report.y = delta_y;
    }

    return mouse_report;
}

// --- QMK 呼び出しフック ---

void pointing_device_init(void) {
    uprintf("====================================\n");
    uprintf("--> pointing_device_init() CALLED!\n");
    uprintf("====================================\n");
    paw3204_init();
}

bool pointing_device_task(void) {
    report_mouse_t mouse_report = pointing_device_get_report();

    // 1. センサー値を読み取って更新
    mouse_report = paw3204_read(mouse_report);
    
    // 2. ユーザーフック処理
    mouse_report = pointing_device_task_user(mouse_report);

    // 3. 移動量がある場合のみQMKの内部レポートを更新して送信
    if (mouse_report.x != 0 || mouse_report.y != 0 || mouse_report.buttons != 0) {
        pointing_device_set_report(mouse_report);
        pointing_device_send();
    }

    return true;
}