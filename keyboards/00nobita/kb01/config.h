// Copyright 2023 nobitan (@nobitan)
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

/*
 * Feature disable options
 *  These options are also useful to firmware size reduction.
 */

/* disable debug print */
//#define NO_DEBUG

/* disable print */
//#define NO_PRINT

/* disable action features */
//#define NO_ACTION_LAYER
//#define NO_ACTION_TAPPING
//#define NO_ACTION_ONESHOT  


#define WS2812_DI_PIN D3
#define RGBLIGHT_LAYERS
#define RGBLED_NUM 16
#define RGBLED_SPLIT { 8, 8 }
#define RGBLIGHT_MAX_LAYERS 4

#ifdef RGBLIGHT_ENABLE
    #undef RGBLED_NUM
    // select individual effect 
    #define RGBLIGHT_EFFECT_BREATHING
    #define RGBLIGHT_EFFECT_RAINBOW_MOOD
    #define RGBLIGHT_EFFECT_RAINBOW_SWIRL
    //#define RGBLIGHT_EFFECT_SNAKE
    //#define RGBLIGHT_EFFECT_KNIGHT
    //#define RGBLIGHT_EFFECT_CHRISTMAS
    //#define RGBLIGHT_EFFECT_GRADIENT
    //#define RGBLIGHT_EFFECT_TWINKLE
    
    #define RGBLIGHT_SLEEP

    #define RGBLIGHT_LIMIT_VAL 120
	#define RGBLIGHT_HUE_STEP 10
	#define RGBLIGHT_SAT_STEP 17
	#define RGBLIGHT_VAL_STEP 12
#endif

#define SOFT_SERIAL_PIN D2
#define SPLIT_HAND_MATRIX_GRID B1, B5


#ifdef OLED_ENABLE
	/* Custom font */
	#define OLED_FONT_H "keyboards/nobitan/kb01/common/glcdfont.c"
#endif

#define MATRIX_MASKED



/*TEST pad 0 B3
  TEST pad 1 B2
  TEST PAD 2 B6 */


/*
#define PS2_CLOCK_PIN   B2 //B2はPCINT2
#define PS2_DATA_PIN    B3

#define PS2_INT_INIT()  do {    \
    PCICR |= (1<<PCIE0);        \
} while (0)
#define PS2_INT_ON()  do {      \
    PCMSK0 |= (1<<PCINT2);      \
} while (0)
#define PS2_INT_OFF() do {		\
    PCMSK0 &= ~(1<<PCINT2);		\
} while (0)
#define PS2_INT_VECT   PCINT0_vect
*/

#define PAW3204_SCLK_PIN B2
#define PAW3204_SDIO_PIN B3

//#define USE_I2C
//#define SSD1306OLED
