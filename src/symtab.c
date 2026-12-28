#include "rvasm.h"

int symtab_define(symtab_t *t, const char *name, uint32_t addr, int line) {
  const symbol_t *old = symtab_find(t, name);

  if (old) {
    return old->line;
  }

  if (t->count == t->cap) {
    size_t    cap = t->cap ? t->cap * 2 : 16;
    symbol_t *cpy = realloc(t->symbols, cap * sizeof(symbol_t));

    if (!cpy) {
      return ERR;
    }

    t->symbols = cpy;
    t->cap     = cap;
  }

  size_t  len = strlen(name) + 1;
  char   *cpy = malloc(len);

  if (!cpy) {
    return ERR;
  }

  memcpy(cpy, name, len);

  t->symbols[t->count++] = (symbol_t){ cpy, addr, line};

  return OK;
}

const symbol_t *symtab_find(const symtab_t *t, const char *name) {
  for (size_t i = 0; i < t->count; i++) {
    if (!strcmp(name, t->symbols[i].name)) {
      return &t->symbols[i];
    }
  }

  return NULL;
}

void symtab_free(symtab_t *t) {
  for (size_t i = 0; i < t->count; i++) {
    free(t->symbols[i].name);
  }

  free(t->symbols);
  memset(t, 0, sizeof(symtab_t));
}
