#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include "core.h"
#include "key_generate.h"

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

int main(void) {
    /* FIPS-197 Appendix C.1 test vector */
    uint8_t key[16] = {
        0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
        0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f
    };
    uint8_t plaintext[16] = {
        0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77,
        0x88, 0x99, 0xaa, 0xbb, 0xcc, 0xdd, 0xee, 0xff
    };
    const char *expected_ct = "69c4e0d86a7b0430d8cdb78070b4c55a";

    uint8_t round_keys[11][4][4];
    key_expansion(key, round_keys);

    uint8_t state[4][4];
    bytes_to_state(plaintext, state);

    /* Manually chain the 4 transforms (add_round_key, sub_bytes,
     * shift_rows, mix_columns) through the full AES-128 cipher
     * to test them together before writing aes128_encrypt(). */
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

    uint8_t ciphertext[16];
    state_to_bytes(state, ciphertext);

    char actual[33];
    int pos = 0;
    for (int i = 0; i < 16; i++) {
        pos += sprintf(actual + pos, "%02x", ciphertext[i]);
    }
    actual[32] = '\0';

    printf("Ciphertext: %s\n", actual);
    printf("Expected  : %s\n", expected_ct);
    printf("%s\n", strcmp(actual, expected_ct) == 0 ? "PASS" : "FAIL");

    /* Decrypt the ciphertext back and check round-trip against plaintext. */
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

    uint8_t decrypted[16];
    state_to_bytes(state, decrypted);

    char actual_pt[33];
    char expected_pt[33];
    pos = 0;
    int pos_exp = 0;
    for (int i = 0; i < 16; i++) {
        pos += sprintf(actual_pt + pos, "%02x", decrypted[i]);
        pos_exp += sprintf(expected_pt + pos_exp, "%02x", plaintext[i]);
    }
    actual_pt[32] = '\0';
    expected_pt[32] = '\0';

    printf("\nDecrypted : %s\n", actual_pt);
    printf("Expected  : %s\n", expected_pt);
    printf("%s\n", strcmp(actual_pt, expected_pt) == 0 ? "ROUND-TRIP PASS" : "ROUND-TRIP FAIL");

    return 0;
}
