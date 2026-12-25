#ifndef ASSEMBLE_H
#define ASSEMBLE_H

typedef struct program {
  uint32_t *words;
  size_t    size;
  size_t    cap;
} program_t;

void free_program(program_t *);
int  assemble(FILE *, program_t *);

#endif
