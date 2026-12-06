#include "core.h"
#include "aes_table.h"

uint8_t gmul(uint8_t a, uint8_t b) {
    uint8_t p = 0;
    for (int i = 0; i < 8; i++) {
        if (b & 1) {
            p ^= a;
        }
        uint8_t hi_bit_set = a & 0x80;
        a <<= 1;
        if (hi_bit_set) {
            a ^= 0x1B;
        }
        b >>= 1;
    }
    return p;
}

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

void inv_sub_bytes(uint8_t state[4][4]) {
    for (int row = 0; row < 4; row++) {
        for (int col = 0; col < 4; col++) {
            state[row][col] = INV_SBOX[state[row][col]];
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

void inv_shift_rows(uint8_t state[4][4]) {
    for (int row = 1; row < 4; row++) {
        uint8_t temp[4];
        for (int col = 0; col < 4; col++) {
            temp[col] = state[row][(col - row + 4) % 4];
        }
        for (int col = 0; col < 4; col++) {
            state[row][col] = temp[col];
        }
    }
}

void mix_columns(uint8_t state[4][4]) {
    for (int col = 0; col < 4; col++) {
        uint8_t s0 = state[0][col];
        uint8_t s1 = state[1][col];
        uint8_t s2 = state[2][col];
        uint8_t s3 = state[3][col];

        state[0][col] = gmul(s0, 2) ^ gmul(s1, 3) ^ s2 ^ s3;
        state[1][col] = s0 ^ gmul(s1, 2) ^ gmul(s2, 3) ^ s3;
        state[2][col] = s0 ^ s1 ^ gmul(s2, 2) ^ gmul(s3, 3);
        state[3][col] = gmul(s0, 3) ^ s1 ^ s2 ^ gmul(s3, 2);
    }
}

void inv_mix_columns(uint8_t state[4][4]) {
    for (int col = 0; col < 4; col++) {
        uint8_t s0 = state[0][col];
        uint8_t s1 = state[1][col];
        uint8_t s2 = state[2][col];
        uint8_t s3 = state[3][col];

        state[0][col] = gmul(s0, 0x0e) ^ gmul(s1, 0x0b) ^ gmul(s2, 0x0d) ^ gmul(s3, 0x09);
        state[1][col] = gmul(s0, 0x09) ^ gmul(s1, 0x0e) ^ gmul(s2, 0x0b) ^ gmul(s3, 0x0d);
        state[2][col] = gmul(s0, 0x0d) ^ gmul(s1, 0x09) ^ gmul(s2, 0x0e) ^ gmul(s3, 0x0b);
        state[3][col] = gmul(s0, 0x0b) ^ gmul(s1, 0x0d) ^ gmul(s2, 0x09) ^ gmul(s3, 0x0e);
    }
}

static void bytes_to_state(const uint8_t in[16], uint8_t state[4][4]) {
    for (int col = 0; col < 4; col++) {
        for (int row = 0; row < 4; row++) {
            state[row][col] = in[4 * col + row];
        }
    }
}

static void state_to_bytes(const uint8_t state[4][4], uint8_t out[16]) {
    for (int col = 0; col < 4; col++) {
        for (int row = 0; row < 4; row++) {
            out[4 * col + row] = state[row][col];
        }
    }
}

void aes128_encrypt(const uint8_t plaintext[16], const uint8_t round_keys[11][4][4], uint8_t ciphertext[16]) {
    uint8_t state[4][4];
    bytes_to_state(plaintext, state);

    add_round_key(state, round_keys[0]);

    for (int r = 1; r <= 9; r++) {
        sub_bytes(state);
        shift_rows(state);
        mix_columns(state);
        add_round_key(state, round_keys[r]);
    }

    sub_bytes(state);
    shift_rows(state);
    add_round_key(state, round_keys[10]);

    state_to_bytes(state, ciphertext);
}

void aes128_decrypt(const uint8_t ciphertext[16], const uint8_t round_keys[11][4][4], uint8_t plaintext[16]) {
    uint8_t state[4][4];
    bytes_to_state(ciphertext, state);

    add_round_key(state, round_keys[10]);

    for (int r = 9; r >= 1; r--) {
        inv_shift_rows(state);
        inv_sub_bytes(state);
        add_round_key(state, round_keys[r]);
        inv_mix_columns(state);
    }

    inv_shift_rows(state);
    inv_sub_bytes(state);
    add_round_key(state, round_keys[0]);

    state_to_bytes(state, plaintext);
}
