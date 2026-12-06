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