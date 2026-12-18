#ifndef INSTR_TABLE_H
#define INSTR_TABLE_H

#include <stdint.h>

typedef enum format {
 FMT_R, FMT_I, FMT_SHIFT
} format_t;

typedef struct instr_def {
  const char *name;
  format_t    fmt;
  uint8_t     opcode;
  uint8_t     funct3;
  uint8_t     funct7;
} instr_def_t;

static const instr_def_t INSTRS[] = {
  // R-type
  {"add" , FMT_R, 0x33, 0x0, 0x00},
  {"sub" , FMT_R, 0x33, 0x0, 0x20},
  {"xor" , FMT_R, 0x33, 0x4, 0x00},
  {"or"  , FMT_R, 0x33, 0x6, 0x00},
  {"and" , FMT_R, 0x33, 0x7, 0x00},
  {"sll" , FMT_R, 0x33, 0x1, 0x00},
  {"srl" , FMT_R, 0x33, 0x5, 0x00},
  {"sra" , FMT_R, 0x33, 0x5, 0x20},
  {"slt" , FMT_R, 0x33, 0x2, 0x00},
  {"sltu", FMT_R, 0x33, 0x3, 0x00},
};

#define NINSTR (sizeof(INSTRS) / sizeof(INSTRS[0]))

#endif
