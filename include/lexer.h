#ifndef LEXER_H
#define LEXER_H

typedef struct line {
  int  lineno;
  char label[64];
  char mnemonic[16];
  char operands[3][64];
  int  nops;
} line_t;

#define issep(c) ((c == ',') || (isspace((unsigned char)c)))

int next_tok(const char **, char *);
int lex_line(const char *, int, line_t *);

#endif
