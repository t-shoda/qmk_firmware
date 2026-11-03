#pragma once

#include "quantum.h"

// PAW3212DB レジスタ定義
#define PAW3212_PRODUCT_ID1         0x00
#define PAW3212_PRODUCT_ID2         0x01
#define PAW3212_MOTION_STATUS       0x02
#define PAW3212_DELTA_X             0x03
#define PAW3212_DELTA_Y             0x04
#define PAW3212_OPERATION_MODE      0x05
#define PAW3212_CONFIGURATION       0x06

// CPI設定用ビットマスク
#define PAW3212_CPI_800             0x00
#define PAW3212_CPI_1200            0x01
#define PAW3212_CPI_1600            0x02
#define PAW3212_CPI_2400            0x03

void paw3212_init(void);
void paw3212_set_cpi(uint16_t cpi);
report_mouse_t paw3212_read(report_mouse_t mouse_report);