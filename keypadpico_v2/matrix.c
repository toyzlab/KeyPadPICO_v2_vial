#include "matrix.h"
#include "wait.h"
#include "gpio.h"

static const pin_t col_pins[3] = {GP21, GP20, GP19};
static const pin_t row_pins[2] = {GP16, GP17};

void matrix_init_custom(void) {
    // 行ピン (Rows): GP16, GP17 を出力(High)に
    for (uint8_t row = 0; row < 2; row++) {
        gpio_set_pin_output(row_pins[row]);
        gpio_write_pin_high(row_pins[row]);
    }

    // 列ピン (Cols): GP21, GP20, GP19 を内部プルアップ入力に
    for (uint8_t col = 0; col < 3; col++) {
        gpio_set_pin_input_high(col_pins[col]);
    }

    // REプッシュ (GP12): 内部プルアップ入力に
    gpio_set_pin_input_high(GP12);
}

bool matrix_scan_custom(matrix_row_t current_matrix[]) {
    bool changed = false;
    matrix_row_t next_matrix[MATRIX_ROWS] = {0};

    // 1. 3x2 マトリクススキャン（row を Low に落とし、col を読み取る）
    for (uint8_t row = 0; row < 2; row++) {
        gpio_write_pin_low(row_pins[row]);
        wait_us(30);

        for (uint8_t col = 0; col < 3; col++) {
            if (!gpio_read_pin(col_pins[col])) {
                next_matrix[row] |= (1 << col);
            }
        }
        gpio_write_pin_high(row_pins[row]);
        wait_us(30);
    }

    // 2. GP12（REプッシュ）を仮想の [0, 3] にマッピング
    if (!gpio_read_pin(GP12)) {
        next_matrix[0] |= (1 << 3);
    }

    // 3. 変化があったか確認
    for (uint8_t row = 0; row < MATRIX_ROWS; row++) {
        if (current_matrix[row] != next_matrix[row]) {
            current_matrix[row] = next_matrix[row];
            changed = true;
        }
    }

    return changed;
}
