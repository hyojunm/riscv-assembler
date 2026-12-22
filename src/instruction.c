#include "rvasm.h"

const instruction_t *lookup(const char *m) {
  for (size_t i = 0; i < NINSTR; i++) {
    if (!strcmp(m, INSTRS[i].name)) {
      return &INSTRS[i];
    }
  }

  return NULL;
}
