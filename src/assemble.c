#include "rvasm.h"

#include <ctype.h>
#include <stdio.h>
#include <string.h>

int assemble(char *line, int lineno, uint32_t *out, int *empty) {
  char *c = strchr(line, '#');

  if (c) {
    *c = '\0';
  }

  c = strstr(line, "//");

  if (c) {
    *c = '\0';
  }

  char *tok[8];
  int   n = split_tokens(line, tok, 8);

  *empty = (n == 0);

  if (n == 0) {
    return 0;
  }

  if (n < 0) {
    fprintf(stderr, "line %d: too many operands\n", lineno);
    return ERR;
  }

  for (char *p = tok[0]; *p; p++) {
    *p = (char)tolower((unsigned char)*p);
  }

  const instruction_t *d = lookup(tok[0]);

  if (!d) {
    fprintf(stderr, "line %d: unknown instruction %s\n", lineno, tok[0]);
    return ERR;
  }

  if (n != 4) {
    fprintf(stderr, "line %d: '%s' expects 3 operands\n", lineno, d->name);
    return ERR;
  }

  int rd = parse_reg(tok[1]);

  if (rd < 0) {
    fprintf(stderr, "line %d: bad register '%s'\n", lineno, tok[1]);
    return ERR;
  }

  int rs1 = parse_reg(tok[2]);

  if (rs1 < 0) {
    fprintf(stderr, "line %d: bad register '%s'\n", lineno, tok[2]);
    return ERR;
  }

  if (d->fmt == FMT_R) {
    int rs2 = parse_reg(tok[3]);

    if (rs2 < 0) {
      fprintf(stderr, "line %d: bad register '%s'\n", lineno, tok[3]);
      return ERR;
    }

    *out = enc_r(d, rd, rs1, rs2);
    return OK;
  }

  long imm;

  if (parse_imm(tok[3], &imm)) {
    fprintf(stderr, "line %d: bad immediate '%s'\n", lineno, tok[3]);
    return ERR;
  }

  if (d->fmt == FMT_SHIFT) {
    if (imm < 0 || imm > 31) {
      fprintf(stderr, "line %d: shift amount %ld out of range [0,31]\n", lineno, imm);
      return ERR;
    }

    *out = enc_i(d, rd, rs1, (uint32_t)d->funct7 << 5 | (uint32_t)imm);
  } else {
    if (imm < -2048 || imm > 2047) {
      fprintf(stderr, "line %d: immediate %ld out of range [-2048,2047]\n", lineno, imm);
      return ERR;
    }

    *out = enc_i(d, rd, rs1, (uint32_t)imm);
  }

  return OK;
}

int split_tokens(char *line, char **tok, int max) {
  int n = 0;

  for (char *p = strtok(line, " \t\r\n,"); p; p = strtok(NULL, " \t\r\n,")) {
    if (n == max) {
      return ERR;
    }

    tok[n++] = p;
  }

  return n;
}
