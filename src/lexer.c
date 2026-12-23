#include "rvasm.h"

static inline int issep(char c) {
  return (c == ',') || isspace((unsigned char)c);
}

static int next_token(const char **p, char *buf) {
  const char *s = *p;

  while (*s && issep(*s)) {
    s++;
  }

  if (!*s) {
    *p = s;
    return END_OF_LINE;
  }

  size_t n = 0;

  while (*s && !issep(*s)) {
    if (n + 1 >= TOKEN_SIZE) {
      return TOO_LONG;
    }

    buf[n++] = *s++;
  }

  buf[n] = '\0';
  *p = s;

  return GOOD_TOKEN;
}

static void strlower(char *str) {
  for (char *c = str; *c; c++) {
    *c = (char)tolower((unsigned char)*c);
  }
}

int lex_line(const char *src, int lineno, line_t *out) {
  memset(out, 0, sizeof(line_t));
  out->lineno = lineno;

  char   buf[LINE_BUF_SIZE];
  size_t len = strcspn(src, "#\n");

  if (len >= LINE_BUF_SIZE) {
    diag_error(lineno, "line too long");
    return ERR;
  }

  memcpy(buf, src, len);
  buf[len] = '\0';

  char *comment = strstr(buf, "//");

  if (comment) {
    *comment = '\0';
  }

  const char *p = buf;

  char token[TOKEN_SIZE];
  int  retval;

  if ((retval = next_token(&p, token)) == TOO_LONG) {
    diag_error(lineno, "token too long (max %d characters)", TOKEN_SIZE - 1);
    return ERR;
  }

  if (retval == END_OF_LINE) {
    return OK;
  }

  size_t tlen = strlen(token);

  if (token[tlen - 1] == ':') {
    token[tlen - 1] = '\0';
    memcpy(out->label, token, tlen);

    if ((retval = next_token(&p, token)) == TOO_LONG) {
      diag_error(lineno, "token too long (max %d characters)", TOKEN_SIZE - 1);
      return ERR;
    }

    if (retval == END_OF_LINE) {
      return OK;
    }
  }

  strlower(token);
  strcpy(out->mnemonic, token);

  while ((retval = next_token(&p, token)) == GOOD_TOKEN) {
    if (out->nops == MAX_OPS) {
      diag_error(lineno, "too many operands");
      return ERR;
    }

    strcpy(out->operands[out->nops++], token);
  }

  if (retval == TOO_LONG) {
    diag_error(lineno, "token too long (max %d characters)", TOKEN_SIZE - 1);
    return ERR;
  }

  return OK;
}
