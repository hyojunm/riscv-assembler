#include "rvasm.h"

static void print_usage(const char *prog) {
  fprintf(stderr, "usage: %s input.s [-o output.bin] [-b|-h]\n", prog);
}

static int parse_args(int argc, char **argv, options_t *opt) {
  memset(opt, 0, sizeof(options_t));
  opt->format = OUT_HEX;

  if (argc < 2) {
    return ERR;
  }

  for (size_t i = 1; i < (size_t)argc; i++) {
    if (argv[i][0] != FLAG_PREFIX) {
      opt->infile = argv[i];
      continue;
    }

    if ((argv[i][1] == OUT_FLAG) && (i + 1 < (size_t)argc)) {
      opt->outfile = argv[++i];
      continue;
    }

    if (argv[i][1] == BIN_FLAG) {
      opt->format = OUT_BIN;
      continue;
    }

    if (argv[i][1] == HEX_FLAG) {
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

  // TODO handle case where both -b and -f flags are set
  //      => choose one or raise error

  // TODO what if user supplies two letter flags?
  //      e.g., -ba => need to ensure this doesn't get mapped to binary output

  return OK;
}

static int emit(const program_t *prog, const options_t *opt) {
  char *mode  = opt->format == OUT_BIN ? "wb" : "w";
  FILE *outfp = opt->outfile ? fopen(opt->outfile, mode) : stdout;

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
      fwrite(bytes, 1, 4, outfp);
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
  options_t opt;

  if (parse_args(argc, argv, &opt)) {
    print_usage(argv[0]);
    return ERR;
  }

  FILE *infp = fopen(opt.infile, "r");

  if (!infp) {
    perror(opt.infile);
    return ERR;
  }

  program_t prog;

  int retval = assemble(infp, &prog);
  fclose(infp);

  if (!retval) {
    retval = emit(&prog, &opt);
  }

  free_program(&prog);

  return retval;
}
