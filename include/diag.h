#ifndef DIAG_H
#define DIAG_H

#define OK  (0)
#define ERR (-1)

void diag_error(int, const char *, ...);
int  diag_count();

#endif
