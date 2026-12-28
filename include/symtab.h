#ifndef SYMTAB_H
#define SYMTAB_H

typedef struct symbol {
  char     *name;
  uint32_t  addr;
  int       line;
} symbol_t;

typedef struct symtab {
  symbol_t *symbols;
  size_t    count;
  size_t    cap;
} symtab_t;

int             symtab_define(symtab_t *, const char *, uint32_t, int);
const symbol_t *symtab_find(const symtab_t *, const char *);
void            symtab_free(symtab_t *);

#endif
