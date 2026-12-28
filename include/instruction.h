#ifndef INSTR_TABLE_H
#define INSTR_TABLE_H

#include "lexer.h"

typedef enum format {
 FMT_R,
 FMT_I, FMT_SHIFT, FMT_LOAD, FMT_JUMP,
 FMT_S,
 FMT_B,
 FMT_J,
 FMT_U
} format_t;

typedef struct instruction {
  const char *name;
  format_t    fmt;
  uint8_t     opcode;
  uint8_t     funct3;
  uint8_t     funct7;
} instruction_t;

const instruction_t *lookup(const char *);
uint32_t             isize(const line_t *);

#endif
