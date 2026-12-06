#include "core.h"
#include "aes_table.h"

void add_round_key(uint8_t state[4][4], const uint8_t round_key[4][4]) {
    for (int row = 0; row < 4; row++) {
        for (int col = 0; col < 4; col++) {
            state[row][col] ^= round_key[row][col];
        }
    }
}

void sub_bytes(uint8_t state[4][4]) {
    for (int row = 0; row < 4; row++) {
        for (int col = 0; col < 4; col++) {
            state[row][col] = SBOX[state[row][col]];
        }
    }
}

void shift_rows(uint8_t state[4][4]) {
    for (int row = 1; row < 4; row++) {
        uint8_t temp[4];
        for (int col = 0; col < 4; col++) {
            temp[col] = state[row][(col + row) % 4];
        }
        for (int col = 0; col < 4; col++) {
            state[row][col] = temp[col];
        }
    }
}
