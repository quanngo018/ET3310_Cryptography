#ifndef KEY_GENERATE_H
#define KEY_GENERATE_H

#include <stdint.h>

static void split_key(const uint8_t key[16], uint8_t round_key0[4][4]);
static void rot_word(uint8_t word[4]);
static void sub_word(uint8_t word[4]);
static void xor_with_rcon(uint8_t word[4], int round_index);
static void xor_words(const uint8_t a[4], const uint8_t b[4], uint8_t out[4]);

void key_expansion(const uint8_t key[16], uint8_t round_keys[11][4][4]); 

#endif