#include <stdint.h>
#ifndef CORE_H
#define CORE_H

void add_round_key(uint8_t state[4][4], const uint8_t round_key[4][4]);
void sub_bytes(uint8_t state[4][4]);
void shift_rows(uint8_t state[4][4]);

#endif
