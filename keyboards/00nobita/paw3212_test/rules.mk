# 空の走査処理（custom）を使う
MATRIX_DRIVER = custom
# カスタムマトリックス設定（matrix.c を使用するため）
CUSTOM_MATRIX = lite

POINTING_DEVICE_ENABLE = yes
POINTING_DEVICE_DRIVER = custom
SRC += paw3212.c

CONSOLE_ENABLE = yes

BOOTMAGIC_ENABLE = no
MOUSEKEY_ENABLE = no
EXTRAKEY_ENABLE = no