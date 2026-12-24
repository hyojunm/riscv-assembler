#include "rvasm.h"

static const char *ABI[NREG] = {
  "zero", "ra", "sp" , "gp" , "tp", "t0", "t1", "t2",
  "s0"  , "s1", "a0" , "a1" , "a2", "a3", "a4", "a5",
  "a6"  , "a7", "s2" , "s3" , "s4", "s5", "s6", "s7",
  "s8"  , "s9", "s10", "s11", "t3", "t4", "t5", "t6",
};

int parse_reg(const char *s, int *out) {
  if (!strcmp(s, "fp")) {
    *out = FPREG;
    return OK;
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
