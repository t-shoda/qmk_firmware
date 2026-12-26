#include QMK_KEYBOARD_H
#include "print.h"

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [0] = LAYOUT(KC_NO)
};

void keyboard_post_init_user(void) {
    debug_enable = true;
    // ポインティングデバイス以前に、キーボード自体が起動したか確認
    uprintf("\n====================================\n");
    uprintf("=== QMK RP2040 Boot Completed! ===\n");
    uprintf("====================================\n");
}

report_mouse_t pointing_device_task_user(report_mouse_t mouse_report) {
    static uint16_t timer = 0;

    if (timer_elapsed(timer) > 1000) {
        timer = timer_read();
        uprintf("[QMK Report Status] x: %d, y: %d\n", mouse_report.x, mouse_report.y);
    }

    if (mouse_report.x != 0 || mouse_report.y != 0) {
        uprintf(">> Movement Detected! X: %d, Y: %d\n", mouse_report.x, mouse_report.y);
    }

    return mouse_report;
}