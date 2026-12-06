#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include "core.h"
#include "key_generate.h"

static void print_hex(const char *label, const uint8_t bytes[16]) {
    printf("%s: ", label);
    for (int i = 0; i < 16; i++) {
        printf("%02x", bytes[i]);
    }
    printf("\n");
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
    uint8_t expected_ciphertext[16] = {
        0x69, 0xc4, 0xe0, 0xd8, 0x6a, 0x7b, 0x04, 0x30,
        0xd8, 0xcd, 0xb7, 0x80, 0x70, 0xb4, 0xc5, 0x5a
    };

    uint8_t round_keys[11][4][4];
    key_expansion(key, round_keys);

    uint8_t ciphertext[16];
    aes128_encrypt(plaintext, round_keys, ciphertext);

    print_hex("Key              ", key);
    print_hex("Plaintext        ", plaintext);
    print_hex("Ciphertext       ", ciphertext);
    print_hex("Expected          ", expected_ciphertext);
    printf("%s\n", memcmp(ciphertext, expected_ciphertext, 16) == 0 ? "PASS" : "FAIL");

    uint8_t decrypted[16];
    aes128_decrypt(ciphertext, round_keys, decrypted);

    print_hex("\nDecrypted        ", decrypted);
    printf("%s\n", memcmp(decrypted, plaintext, 16) == 0 ? "ROUND-TRIP PASS" : "ROUND-TRIP FAIL");

    return 0;
}
