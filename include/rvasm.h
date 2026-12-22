#ifndef RVASM_H
#define RVASM_H

#include <ctype.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "assemble.h"
#include "encode.h"
#include "lexer.h"
#include "instr_table.h"
#include "operands.h"

#define OK  (0)
#define ERR (-1)

#define FLAG_PREFIX '-'
#define OUT_FLAG    'o'
#define BIN_FLAG    'b'
#define HEX_FLAG    'h'

enum outfmt {
  OUT_BIN,
  OUT_HEX
};

typedef struct options {
  const char *infile;
  const char *outfile;
  enum outfmt format;
} options_t;

#endif
