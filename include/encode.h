#ifndef ENCODE_H
#define ENCODE_H

#include "instruction.h"

uint32_t enc_r(const instruction_t *, int, int, int);
uint32_t enc_i(const instruction_t *, int, int, uint32_t);
uint32_t enc_s(const instruction_t *, int, int, uint32_t);
uint32_t enc_b(const instruction_t *, int, int, uint32_t);
uint32_t enc_u(const instruction_t *, int, uint32_t);
uint32_t enc_j(const instruction_t *, int, uint32_t);

#endif
