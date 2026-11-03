#pragma once

#include "quantum.h"

#define PAW3204_PRODUCT_ID1   0x00
#define PAW3204_PRODUCT_ID2   0x01
#define PAW3204_MOTION_STATUS 0x02
#define PAW3204_DELTA_X       0x03
#define PAW3204_DELTA_Y       0x04

void paw3204_init(void);
report_mouse_t paw3204_read(report_mouse_t mouse_report);