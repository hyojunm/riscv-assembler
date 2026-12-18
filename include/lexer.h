#ifndef LEXER_H
#define LEXER_H

typedef struct instr {
  int  instrno;
  char label[64];
  char mnemonic[16];
  char operands[3][64];
  int  nops;
} instr_t;

int lex_instr(const char *, int, instr_t *);

#endif
