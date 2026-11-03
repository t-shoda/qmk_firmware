#define BOOTMAGIC_ROW 0
#define BOOTMAGIC_COLUMN 1

#ifdef PS2_DRIVER_INTERRUPT
#define PS2_CLOCK_PIN   B2
#define PS2_DATA_PIN    B6

// PCINT0グループ（PORTB全体）の割り込み機能を有効化
#define PS2_INT_INIT()  do {    \
    PCICR |= (1<<PCIE0);        \
} while (0)

// PORTBの中の「PCINT2 (PB2/B2ピン)」の変化だけを監視対象にする
#define PS2_INT_ON()    do {    \
    PCMSK0 |= (1<<PCINT2);      \
} while (0)

// PCINT2ピンの監視をオフにする
#define PS2_INT_OFF()   do {    \
    PCMSK0 &= ~(1<<PCINT2);     \
} while (0)

#define PS2_INT_VECT    PCINT0_vect
#endif
