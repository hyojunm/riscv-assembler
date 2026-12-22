#include "rvasm.h"

static int nerr;

void diag_error(int lineno, const char *fmt, ...) {
  va_list ap;
  va_start(ap, fmt);

  fprintf(stderr, "line %d: ", lineno);
  vfprintf(stderr, fmt, ap);
  fputc('\n', stderr);

  va_end(ap);
  nerr++;
}

int diag_count() {
  return nerr;
}
