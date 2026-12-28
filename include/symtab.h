#ifndef SYMTAB_H
#define SYMTAB_H

typedef struct symbol {
  char     *name;
  uint32_t  addr;
  int       line;
} symbol_t;

typedef struct symtab {
  symbol_t *v;
  size_t    n;
  size_t    cap;
} symtab_t;

#endif
