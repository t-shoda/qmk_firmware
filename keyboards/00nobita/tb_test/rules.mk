MCU = RP2040
MCU_SERIES = RP2040
BOOTLOADER = rp2040

# 空の走査処理（custom）を使う
MATRIX_DRIVER = custom

POINTING_DEVICE_ENABLE = yes
POINTING_DEVICE_DRIVER = custom
#POINTING_DEVICE_DRIVER = paw3204

# カスタムマトリックス設定（matrix.c を使用するため）
CUSTOM_MATRIX = lite

# C言語ソースファイルに paw3212.c と matrix.c を追加
#SRC += paw3212.c matrix.c
#KA8 
SRC += paw3204.c matrix.c

CONSOLE_ENABLE = yes

BOOTMAGIC_ENABLE = no
MOUSEKEY_ENABLE = no
EXTRAKEY_ENABLE = no