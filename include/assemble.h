#ifndef ASSEMBLE_H
#define ASSEMBLE_H

#include "lexer.h"
#include "symtab.h"

typedef struct program {
  uint32_t *words;
  size_t    size;
  size_t    cap;
} program_t;

typedef struct linevec {
  line_t *lines;
  size_t  size;
  size_t  cap;
} linevec_t;

void free_program(program_t *);
int  assemble(FILE *, program_t *);

#endif
