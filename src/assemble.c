#include "rvasm.h"

#define LINE_BUF_SIZE (512)

void free_program(program_t *prog) {
  free(prog->words);
  memset(prog, 0, sizeof(program_t));
}

static int push_program(program_t *prog, uint32_t word) {
  // if already at full capacity, double the array size
  if (prog->size == prog->cap) {
    size_t    cap = prog->cap ? prog->cap * 2 : 64;
    uint32_t *cpy = realloc(prog->words, cap * sizeof(uint32_t));

    if (!cpy) {
      return ERR;
    }

    prog->words = cpy;
    prog->cap   = cap;
  }

  prog->words[prog->size++] = word;

  return OK;
}

static int encode(const line_t *line, uint32_t *out) {
  const instruction_t *d = lookup(line->mnemonic);

  if (!d) {
    diag_error(line->lineno, "unknown instruction '%s'", line->mnemonic);
    return ERR;
  }

  if (line->nops != 3) {
    diag_error(line->lineno, "'%s' expects 3 operands", line->mnemonic);
    return ERR;
  }

  int rd;

  if (parse_reg(line->operands[0], &rd)) {
    diag_error(line->lineno, "bad register '%s'", line->operands[0]);
    return ERR;
  }

  int rs1;

  if (parse_reg(line->operands[1], &rs1)) {
    diag_error(line->lineno, "bad register '%s'", line->operands[1]);
    return ERR;
  }

  if (d->fmt == FMT_R) {
    int rs2;

    if (parse_reg(line->operands[2], &rs2)) {
      diag_error(line->lineno, "bad register '%s'", line->operands[2]);
      return ERR;
    }

    *out = enc_r(d, rd, rs1, rs2);

    return OK;
  }

  long imm;

  if (parse_imm(line->operands[2], &imm)) {
    diag_error(line->lineno, "bad immediate '%s'", line->operands[2]);
    return ERR;
  }

  if (d->fmt == FMT_SHIFT) {
    if (imm < 0 || imm > 31) {
      diag_error(line->lineno, "immediate %ld out of range [0,31]", imm);
      return ERR;
    }

    *out = enc_i(d, rd, rs1, (uint32_t)d->funct7 << 5 | (uint32_t)imm);
  } else {
    if (imm < -2048 || imm > 2047) {
      diag_error(line->lineno, "immediate %ld out of range [-2048,2047]", imm);
      return ERR;
    }

    *out = enc_i(d, rd, rs1, (uint32_t)imm);
  }

  return OK;
}

int assemble(FILE *infp, program_t *prog) {
  char buf[LINE_BUF_SIZE];
  int  lineno = 0;

  while (fgets(buf, LINE_BUF_SIZE, infp)) {
    lineno++;

    line_t   line;
    uint32_t word;

    if (lex_line(buf, lineno, &line)) {
      continue;
    }

    if (line.label[0]) {
      diag_error(lineno, "labels are not supported yet");
      continue;
    }

    if (!line.mnemonic[0]) {
      continue;
    }

    if (encode(&line, &word)) {
      continue;
    }

    if (push_program(prog, word)) {
      diag_error(lineno, "out of memory");
      break;
    }
  }

  return diag_count();
}
