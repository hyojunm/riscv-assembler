#include "rvasm.h"

static token_t next_token(const char **p) {
  const char *s = *p;

  while (*s && isspace((unsigned char)*s)) {
    s++;
  }

  token_t tok = { .type = TOK_WORD, .len = 1 };

  switch (*s) {
    case '\0':
    case '\n':
    case '#':
      tok.type = TOK_EOL;
      tok.len  = 0;
      break;
    case ',':
      tok.type = TOK_COMMA;
      break;
    case '(':
      tok.type = TOK_LPAREN;
      break;
    case ')':
      tok.type = TOK_RPAREN;
      break;
    default:
      tok.len = strcspn(s, " \t\r\n,()#");
  }

  if (tok.len >= TOKEN_SIZE - 1) {
    tok.type = TOK_INVALID;
    return tok;
  }

  memcpy(tok.buf, s, tok.len);
  tok.buf[tok.len] = '\0';

  *p = s + tok.len;

  return tok;
}

static void strlower(char *str) {
  for (char *c = str; *c; c++) {
    *c = (char)tolower((unsigned char)*c);
  }
}

static int strtrim(const char *src, char *buf) {
  size_t len = strcspn(src, "#\n");

  if (len >= LINE_BUF_SIZE) {
    return ERR;
  }

  memcpy(buf, src, len);
  buf[len] = '\0';

  char *comment = strstr(buf, "//");

  if (comment) {
    *comment = '\0';
  }

  return OK;
}

static int lex_operand(const char **p, token_t *tok, line_t *out) {
  memcpy(out->operands[out->nops], tok->buf, tok->len);
  
  size_t pos = tok->len;
  out->operands[out->nops][pos] = '\0';

  token_t curr = *tok;
  token_t next = next_token(p);

  if ((next.type == TOK_COMMA) || (next.type == TOK_EOL)) {
    *tok = next;
    return OK;
  }

  if (next.type == TOK_INVALID) {
    diag_error(out->lineno, "token too long (max %d characters)", TOKEN_SIZE - 1);
    return ERR;
  }

  if (curr.type == TOK_WORD) {
    out->operands[out->nops][pos++] = '(';
    out->operands[out->nops][pos]   = '\0';

    curr = next;
    next = next_token(p);
  }

  if (curr.type != TOK_LPAREN) {
    // current token is guaranteed not to be TOK_EOL or TOK_INVALID
    diag_error(out->lineno, "unexpected character '%c'", curr.buf[0]);
    return ERR;
  }

  if (next.type != TOK_WORD) {
    diag_error(out->lineno, "invalid token after '('");
    return ERR;
  }

  memcpy(&out->operands[out->nops][pos], next.buf, next.len);

  pos += next.len;
  out->operands[out->nops][pos] = '\0';

  curr = next;
  next = next_token(p);

  if (next.type != TOK_RPAREN) {
    diag_error(out->lineno, "invalid token (expected ')')");
    return ERR;
  }

  out->operands[out->nops][pos++] = ')';
  out->operands[out->nops][pos] = '\0';

  curr = next;
  next = next_token(p);

  if ((next.type != TOK_COMMA) && (next.type != TOK_EOL)) {
    diag_error(out->lineno, "invalid token (expected ',' or EOL)");
    return ERR;
  }

  *tok = next;

  return OK;
}

int lex_line(const char *src, int lineno, line_t *out) {
  memset(out, 0, sizeof(line_t));
  out->lineno = lineno;

  char buf[LINE_BUF_SIZE];

  if (strtrim(src, buf)) {
    diag_error(lineno, "line too long (max %d characters)", LINE_BUF_SIZE - 1);
    return ERR;
  }

  const char *p = buf;

  token_t tok = next_token(&p);

  if (tok.type == TOK_EOL) {
    return OK;
  }

  if (tok.type == TOK_INVALID) {
    diag_error(lineno, "token too long (max %d characters)", TOKEN_SIZE - 1);
    return ERR;
  }

  if (tok.buf[tok.len - 1] == ':') {
    tok.buf[tok.len - 1] = '\0';
    memcpy(out->label, tok.buf, tok.len);
    
    tok = next_token(&p);

    if (tok.type == TOK_EOL) {
      return OK;
    }

    if (tok.type == TOK_INVALID) {
      diag_error(lineno, "token too long (max %d characters)", TOKEN_SIZE - 1);
      return ERR;
    }
  }

  strlower(tok.buf);
  strcpy(out->mnemonic, tok.buf);

  token_t prev;
  token_t curr = tok;

  while (true) {
    prev = curr;
    curr = next_token(&p);

    if ((curr.type == TOK_EOL) && (prev.type == TOK_COMMA)) {
      diag_error(lineno, "trailing comma");
      return ERR;
    }

    if (curr.type == TOK_EOL) {
      return OK;
    }

    if (curr.type == TOK_INVALID) {
      diag_error(lineno, "token too long (max %d characters)", TOKEN_SIZE - 1);
      return ERR;
    }

    if (curr.type == TOK_RPAREN) {
      diag_error(lineno, "unexpected closing parenthesis");
      return ERR;
    }

    if (curr.type == TOK_COMMA) {
      diag_error(lineno, "unexpected comma");
      return ERR;
    }

    if (lex_operand(&p, &curr, out)) {
      return ERR;
    }

    out->nops++;
  }

  return OK;
}
