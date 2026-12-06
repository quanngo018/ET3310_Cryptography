# include "key_generate.h"

void split_key(const uint8_t key[16], uint8_t round_key0[4][4]) {
    for (int col = 0; col < 4; col++) {
        for (int row = 0; row < 4; row++) {
            round_key0[row][col] = key[4 * col + row];
        }
    }
}