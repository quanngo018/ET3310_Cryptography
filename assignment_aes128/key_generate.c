#include "key_generate.h"
#include "aes_table.h"

static void split_key(const uint8_t key[16], uint8_t round_key0[4][4]) {
    for (int col = 0; col < 4; col++) {
        for (int row = 0; row < 4; row++) {
            round_key0[row][col] = key[4 * col + row];
        }
    }
}

static void rot_word(uint8_t word[4]) {
    uint8_t temp = word[0];
    for (int i = 0; i < 3; i++) {
        word[i] = word[i + 1];
    }
    word[3] = temp;
}

static void sub_word(uint8_t word[4]) {
    for (int i = 0; i < 4; i++) {
        word[i] = SBOX[word[i]];
    }
}

static void xor_with_rcon(uint8_t word[4], int round_index) {
    word[0] ^= RCON[round_index];
}

static void xor_words(const uint8_t a[4], const uint8_t b[4], uint8_t out[4]) {
    for (int i = 0; i < 4; i++) {
        out[i] = a[i] ^ b[i];
    }
}

void key_expansion(const uint8_t key[16], uint8_t round_keys[11][4][4]) {
    split_key(key, round_keys[0]);

    for (int i = 4; i < 44; i++) {
        int r = i / 4;
        int col = i % 4;

        /* temp = w[i-1] */
        uint8_t temp[4];
        if (col == 0) {
            for (int row = 0; row < 4; row++) {
                temp[row] = round_keys[r - 1][row][3];
            }
        } else {
            for (int row = 0; row < 4; row++) {
                temp[row] = round_keys[r][row][col - 1];
            }
        }

        if (col == 0) {
            rot_word(temp);
            sub_word(temp);
            xor_with_rcon(temp, r);
        }

        /* prev = w[i-4] */
        uint8_t prev[4];
        for (int row = 0; row < 4; row++) {
            prev[row] = round_keys[r - 1][row][col];
        }

        uint8_t result[4];
        xor_words(prev, temp, result);

        for (int row = 0; row < 4; row++) {
            round_keys[r][row][col] = result[row];
        }
    }
}