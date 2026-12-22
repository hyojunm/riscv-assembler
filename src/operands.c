#include "rvasm.h"

#include <errno.h>
#include <stdlib.h>
#include <string.h>

int parse_reg(const char *s, int *out) {
  if (!strcmp(s, "fp")) {
    return FPREG;
  }

  for (int i = 0; i < NREG; i++) {
    if (!strcmp(s, ABI[i])) {
      *out = i;
      return OK;
    }
  }

  if (s[0] == 'x' && isdigit((unsigned char)s[1])) {
    char *end;
    long n = strtol(s + 1, &end, 10);

    if (*end == '\0' && n >= 0 && n <= 31) {
      *out = (int)n;
      return OK;
    }
  }

  return ERR;
}

int parse_imm(const char *s, long *out) {
  char *end;
  errno = 0;

  long v = strtol(s, &end, 0);

  if (end == s || *end != '\0' || errno) {
    return ERR;
  }

  *out = v;

  return OK;
}
