#ifndef LEXER_H
#define LEXER_H

#define TOKEN_SIZE  (64)
#define MAX_OPS     (3)

typedef enum token_type {
  TOK_WORD, TOK_COMMA, TOK_LPAREN, TOK_RPAREN, TOK_EOL, TOK_INVALID
} token_type_t;

typedef struct token {
  token_type_t type;
  char         buf[TOKEN_SIZE];
  size_t       len;
} token_t;

typedef struct line {
  int  lineno;
  char label[64];
  char mnemonic[16];
  char operands[3][64];
  int  nops;
} line_t;

int lex_line(const char *, int, line_t *);

#endif
