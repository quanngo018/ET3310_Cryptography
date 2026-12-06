#include "core.h"

void add_round_key(uint8_t state[4][4], const uint8_t round_key[4][4]) {
    for (int row = 0; row < 4; row++) {
        for (int col = 0; col < 4; col++) {
            state[row][col] ^= round_key[row][col];
        }
    }
}
