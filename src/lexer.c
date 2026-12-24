#include "rvasm.h"

static int next_token(const char **p, char *buf) {
  const char *s = *p;

  while (*s && isspace((unsigned char)*s)) {
    s++;
  }

  if (!*s) {
    *p = s;
    return END_OF_LINE;
  }

  size_t n = 0;

  while (*s && !isspace((unsigned char)*s)) {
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

static int lex_operands(const char *p, line_t *out) {
  while (*p && isspace((unsigned char)*p)) {
    p++;
  }

  if (!*p) {
    return END_OF_LINE;
  }

  while (true) {
    const char *start = p;

    while (*p && *p != ',') {
      p++;
    }

    const char *end = p;

    while ((start < end) && isspace((unsigned char)*start)) {
      start++;
    }

    while ((end > start) && isspace((unsigned char)*(end - 1))) {
      end--;
    }

    if (start == end) {
      diag_error(out->lineno, "empty operand");
      return ERR;
    }

    for (const char *q = start; q < end; q++) {
      if (isspace((unsigned char)*q)) {
        diag_error(out->lineno, "expected ',' between operands");
        return ERR;
      }
    }

    if ((size_t)(end - start) >= TOKEN_SIZE) {
      diag_error(out->lineno, "token too long (max %d characters)", TOKEN_SIZE - 1);
      return ERR;
    }

    if (out->nops == MAX_OPS) {
      diag_error(out->lineno, "too many operands");
      return ERR;
    }

    memcpy(out->operands[out->nops], start, (size_t)(end - start));
    out->operands[out->nops++][end - start] = '\0';

    if (*p == ',') {
      p++;
      continue;
    }

    break;
  }

  return OK;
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

  return lex_operands(p, out);
}
