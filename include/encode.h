#ifndef ENCODE_H
#define ENCODE_H

#include "instr_table.h"

#include <stdint.h>

uint32_t enc_r(const instr_def_t *, int, int, int);
uint32_t enc_i(const instr_def_t *, int, int, uint32_t);

#endif
