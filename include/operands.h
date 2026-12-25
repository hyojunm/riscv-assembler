#ifndef OPERANDS_H
#define OPERANDS_H

#define NREG  (32)
#define FPREG (8) // frame pointer

int parse_reg(const char *, int *);
int parse_imm(const char *, long *);
int parse_mem(const char *, long *, int *) {
// offset(reg)

#endif
