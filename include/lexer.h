#ifndef LEXER_H
#define LEXER_H

#define TOKEN_SIZE  (64)
#define MAX_OPS     (3)

#define TOO_LONG    (-1)
#define END_OF_LINE (0)
#define GOOD_TOKEN  (1)

typedef struct line {
  int  lineno;
  char label[64];
  char mnemonic[16];
  char operands[3][64];
  int  nops;
} line_t;

#define issep(c) ((c == ',') || (isspace((unsigned char)c)))

int lex_line(const char *, int, line_t *);

#endif
