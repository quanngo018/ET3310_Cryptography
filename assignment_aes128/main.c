#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include "key_generate.h"

int main(void) {
    /* FIPS-197 Appendix A.1 test vector */
    uint8_t key[16] = {
        0x2b, 0x7e, 0x15, 0x16, 0x28, 0xae, 0xd2, 0xa6,
        0xab, 0xf7, 0x15, 0x88, 0x09, 0xcf, 0x4f, 0x3c
    };

    const char *expected[11] = {
        "2b7e151628aed2a6abf7158809cf4f3c",
        "a0fafe1788542cb123a339392a6c7605",
        "f2c295f27a96b9435935807a7359f67f",
        "3d80477d4716fe3e1e237e446d7a883b",
        "ef44a541a8525b7fb671253bdb0bad00",
        "d4d1c6f87c839d87caf2b8bc11f915bc",
        "6d88a37a110b3efddbf98641ca0093fd",
        "4e54f70e5f5fc9f384a64fb24ea6dc4f",
        "ead27321b58dbad2312bf5607f8d292f",
        "ac7766f319fadc2128d12941575c006e",
        "d014f9a8c9ee2589e13f0cc8b6630ca6"
    };

    uint8_t round_keys[11][4][4];
    key_expansion(key, round_keys);

    int all_pass = 1;
    for (int r = 0; r < 11; r++) {
        char actual[33];
        int pos = 0;
        for (int col = 0; col < 4; col++) {
            for (int row = 0; row < 4; row++) {
                pos += sprintf(actual + pos, "%02x", round_keys[r][row][col]);
            }
        }
        actual[32] = '\0';

        int pass = (strcmp(actual, expected[r]) == 0);
        if (!pass) all_pass = 0;

        printf("Round %2d: %s  expected: %s  %s\n",
               r, actual, expected[r], pass ? "PASS" : "FAIL");
    }

    printf("\n%s\n", all_pass ? "ALL ROUND KEYS PASS" : "SOME ROUND KEYS FAILED");

    return 0;
}
