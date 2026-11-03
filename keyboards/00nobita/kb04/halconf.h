#pragma once

// SERIAL を無効化し、SIO のみに
#define HAL_USE_SERIAL FALSE
#define HAL_USE_SIO    TRUE

#define HAL_USE_I2C TRUE

#include_next <halconf.h>
