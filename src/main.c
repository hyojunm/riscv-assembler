#include <stdio.h>

int main(int argc, char **argv) {
  if (argc < 2) {
    fprintf(stderr, "usage: %s input.s [-o output.bin]\n", argv[0]);
    return 1;
  }

  fprintf(stderr, "rvasm: not implemented yet\n");
  return 1;
}
