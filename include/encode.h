#ifndef ENCODE_H
#define ENCODE_H

#include "instr_table.h"

#include <stdint.h>

uint32_t enc_r(const instruction_t *, int, int, int);
uint32_t enc_i(const instruction_t *, int, int, uint32_t);

#endif
