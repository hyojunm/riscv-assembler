#include "rvasm.h"

#include <stdio.h>
#include <stdint.h>
#include <string.h>

#define FLAG_PREFIX '-'
#define OUT_FLAG    'o'
#define BIN_FLAG    'b'
#define HEX_FLAG    'h'

enum outfmt {
  OUT_BIN,
  OUT_HEX
};

struct options {
  const char *infile;
  const char *outfile;
  enum outfmt format;
};

struct program {
  uint32_t *words;
  size_t    size;
  size_t    cap;
};

static void print_usage(const char *prog) {
  fprintf(stderr, "usage: %s input.s [-o output.bin] [-b|-h]\n", prog);
}

static int parse_args(int argc, char **argv, struct options *opt) {
  memset(opt, 0, sizeof(struct options));
  opt->format = OUT_HEX;

  if (argc < 2) {
    return ERR;
  }

  for (size_t i = 1; i < argc; i++) {
    if (argv[i][0] != FLAG_PREFIX) {
      opt->infile = argv[i];
      continue;
    }

    if ((argv[i][1] == OUT_FLAG) && (i + 1 < argc)) {
      opt->outfile = argv[++i];
      continue;
    }

    if ((argv[i][1] == BIN_FLAG) && (i + 1 < argc)) {
      opt->format = OUT_BIN;
      continue;
    }

    if ((argv[i][1] == HEX_FLAG) && (i + 1 < argc)) {
      opt->format = OUT_HEX;
      continue;
    }

    return ERR;
  }

  // must have a source file
  if (!opt->infile) {
    return ERR;
  }

  // TODO check whether files have correct extension? is this necessary?
  //      e.g., check if input is .s file

  // TODO if outfile is empty, use a default file instead of stdout
  //      e.g., use output.bin or use same name as input file

  return OK;
}

static int emit(const struct program *prog, const struct options *opt) {
  FILE *outfp = opt->outfile ? fopen(opt->outfile, opt->format == OUT_BIN ? "wb" : "w") : stdout;

  if (!outfp) {
    perror(opt->outfile);
    return ERR;
  }

  for (size_t i = 0; i < prog->size; i++) {
    uint32_t word = prog->words[i];

    // little-endian
    if (opt->format == OUT_BIN) {
      uint8_t bytes[4] = { word,
                           word >> 8,
                           word >> 16,
                           word >> 24 };
      fwrite(bytes, 1, 4, out);
    }

    if (opt->format == OUT_HEX) {
      fprintf(outfp, "%08x\n", word);
    }
  }

  if (outfp != stdout) {
    fclose(outfp);
  }

  return OK;
}

int main(int argc, char **argv) {
  struct options opt;

  if (parse_args(argc, argv, &opt)) {
    print_usage();
    return ERR;
  }

  FILE *infp = fopen(opt->infile, "r");

  if (!infp) {
    perror(opt->infile);
    return ERR;
  }

  struct program prog;

  int retval = assemble(infp, &prog);
  fclose(infp);

  if (!retval) {
    retval = emit(&prog, &opt);
  }

  free_program(&prog);

  return retval;
}
