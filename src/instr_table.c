#include "rvasm.h"

#include <string.h>

const instr_def_t *lookup(const char *m) {
  for (size_t i = 0; i < NINSTR; i++) {
    if (!strcmp(INSTRS[i].name, m)) {
      return &INSTRS[i];
    }
  }

  return NULL;
}
