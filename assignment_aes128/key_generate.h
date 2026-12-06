#ifndef KEY_GENERATE_H
#define KEY_GENERATE_H

#include <stdint.h>

void key_expansion(const uint8_t key[16], uint8_t round_keys[11][4][4]);

#endif