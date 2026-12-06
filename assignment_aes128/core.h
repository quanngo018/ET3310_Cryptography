#include <stdint.h>
#ifndef CORE_H
#define CORE_H

uint8_t gmul(uint8_t a, uint8_t b);
void add_round_key(uint8_t state[4][4], const uint8_t round_key[4][4]);
void sub_bytes(uint8_t state[4][4]);
void inv_sub_bytes(uint8_t state[4][4]);
void shift_rows(uint8_t state[4][4]);
void inv_shift_rows(uint8_t state[4][4]);
void mix_columns(uint8_t state[4][4]);
void inv_mix_columns(uint8_t state[4][4]);

#endif
