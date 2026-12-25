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
    if (!strncmp(s, ABI[i], strlen(ABI[i]))) {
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

int parse_mem(const char *s, long *imm, int *reg) {
  char *end;

  *imm = strtol(s, &end, 0);

  while (*end && isspace(*end)) {
    end++;
  }

  if (!*end || *end != '(') {
    return ERR;
  }

  const char *name  = end + 1;
  const char *close = strchr(name, ')');

  if (!close || close[1] != '\0') {
    return ERR;
  }

  int  nlen = strlen(name);
  char *buf = malloc(nlen);

  strncpy(buf, name, nlen - 1);
  buf[nlen - 1] = '\0';

  // TODO Does `sw a0, 8(a1oof)` fail?
  int retval = parse_reg((const char *)buf, reg);

  free(buf);
  
  return retval;
}
