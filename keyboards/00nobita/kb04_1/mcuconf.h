#pragma once

#include_next <mcuconf.h>

#undef RP_I2C_USE_I2C1
//もし I2CD0 を使う場合は、代わりに RP_I2C_USE_I2C0 TRUE
#define RP_I2C_USE_I2C1 TRUE

// RP2040の内部UART周辺回路を有効化する
#undef RP_UART_USE_UART0
#define RP_UART_USE_UART0 TRUE

#undef RP_UART_USE_UART1
#define RP_UART_USE_UART1 TRUE