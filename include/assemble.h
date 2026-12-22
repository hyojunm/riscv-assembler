#ifndef ASSEMBLE_H
#define ASSEMBLE_H

typedef struct program {
  uint32_t *words;
  size_t    size;
  size_t    cap;
} program_t;

int  assemble(char *, int, uint32_t *, int *);
void free_program(program_t *);

#endif
