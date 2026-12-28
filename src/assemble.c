#include "rvasm.h"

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

static void free_linevec(linevec_t *lv) {
  free(lv->lines);
  memset(lv, 0, sizeof(linevec_t));
}

static int push_linevec(linevec_t *lv, const line_t *ln) {
  if (lv->size == lv->cap) {
    size_t  cap = lv->cap ? lv->cap * 2 : 64;
    line_t *cpy = realloc(lv->lines, cap * sizeof(line_t));

    if (!cpy) {
      return ERR;
    }

    lv->lines = cpy;
    lv->cap   = cap;
  }

  lv->lines[lv->size++] = *ln;

  return OK;
}

static int rtype(const line_t *line, const instruction_t *d, uint32_t *out) {
  if (line->nops != 3) {
    diag_error(line->lineno, "'%s' expects 3 operands, got %d\n", line->mnemonic, line->nops);
    return ERR;
  }

  int rd;
  int rs1;
  int rs2;

  if (parse_reg(line->operands[0], &rd)) {
    diag_error(line->lineno, "bad register '%s'", line->operands[0]);
    return ERR;
  }

  if (parse_reg(line->operands[1], &rs1)) {
    diag_error(line->lineno, "bad register '%s'", line->operands[1]);
    return ERR;
  }

  if (parse_reg(line->operands[2], &rs2)) {
    diag_error(line->lineno, "bad register '%s'", line->operands[2]);
    return ERR;
  }

  *out = enc_r(d, rd, rs1, rs2);

  return OK;
}

static int itype(const line_t *line, const instruction_t *d, uint32_t *out) {
  if (line->nops != 3) {
    diag_error(line->lineno, "'%s' expects 3 operands, got %d\n", line->mnemonic, line->nops);
    return ERR;
  }

  int  rd;
  int  rs1;
  long imm;

  if (parse_reg(line->operands[0], &rd)) {
    diag_error(line->lineno, "bad register '%s'", line->operands[0]);
    return ERR;
  }

  if (parse_reg(line->operands[1], &rs1)) {
    diag_error(line->lineno, "bad register '%s'", line->operands[1]);
    return ERR;
  }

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
  }

  if (d->fmt == FMT_I) {
    if (imm < -2048 || imm > 2047) {
      diag_error(line->lineno, "immediate %ld out of range [-2048,2047]", imm);
      return ERR;
    }

    *out = enc_i(d, rd, rs1, (uint32_t)imm);
  }

  return OK;
}

static int stype(const line_t *line, const instruction_t *d, uint32_t *out) {
  if (line->nops != 2) {
    diag_error(line->lineno, "'%s' expects 2 operands, got %d\n", line->mnemonic, line->nops);
    return ERR;
  }

  int  rs1;
  int  rs2;
  long imm;

  if (parse_reg(line->operands[0], &rs2)) {
    diag_error(line->lineno, "bad register '%s'", line->operands[0]);
    return ERR;
  }

  if (parse_mem(line->operands[1], &imm, &rs1)) {
    diag_error(line->lineno, "bad memory location '%s'", line->operands[1]);
    return ERR;
  }

  if (imm < -2048 || imm > 2047) {
    diag_error(line->lineno, "immediate %ld out of range [-2048,2047]", imm);
    return ERR;
  }

  if (d->fmt == FMT_S) {
    *out = enc_s(d, rs1, rs2, (uint32_t)imm);
  }

  if (d->fmt == FMT_LOAD) {
    *out = enc_i(d, rs2, rs1, (uint32_t)imm);
  }

  return OK;
}

static int btype(const line_t *line, const instruction_t *d, uint32_t *out) {
  if (line->nops != 3) {
    diag_error(line->lineno, "'%s' expects 3 operands, got %d\n", line->mnemonic, line->nops);
    return ERR;
  }

  int rs1;
  int rs2;

  if (parse_reg(line->operands[1], &rs1)) {
    diag_error(line->lineno, "bad register '%s'", line->operands[1]);
    return ERR;
  }

  if (parse_reg(line->operands[2], &rs2)) {
    diag_error(line->lineno, "bad register '%s'", line->operands[2]);
    return ERR;
  }

  return OK;
}

static int encode(const line_t *line, uint32_t pc, const symtab_t *sym, uint32_t *out) {
  const instruction_t *d = lookup(line->mnemonic);

  if (!d) {
    diag_error(line->lineno, "unknown instruction '%s'", line->mnemonic);
    return ERR;
  }

  switch (d->fmt) {
    case FMT_R:
      return rtype(line, d, out);
    case FMT_I:
    case FMT_SHIFT:
      return itype(line, d, out);
    case FMT_S:
    case FMT_LOAD:
      return stype(line, d, out);
    default:
      diag_error(line->lineno, "unsupported instruction type");
  }

  return ERR;
}

int assemble(FILE *infp, program_t *prog) {
  char     buf[LINE_BUF_SIZE];
  int      lineno = 0;
  uint32_t pc     = 0;

  symtab_t  sym;
  linevec_t lv;

  memset(&sym, 0, sizeof(symtab_t));
  memset(&lv, 0, sizeof(linevec_t));

  // pass 1
  while (fgets(buf, LINE_BUF_SIZE, infp)) {
    lineno++;

    line_t line;

    if (lex_line(buf, lineno, &line)) {
      continue;
    }

    if (line.label[0]) {
      symtab_define(&sym, line.label, pc, lineno);
    }

    if (!line.mnemonic[0]) {
      continue;
    }

    if (push_linevec(&lv, &line)) {
      diag_error(lineno, "out of memory");
      break;
    }

    pc += isize(&line);
  }

  if (diag_count()) {
    return diag_count();
  }

  pc = 0;

  // pass 2
  for (size_t i = 0; i < lv.size; i++) {
    uint32_t word;

    if (!encode(&lv.lines[i], pc, &sym, &word) &&
        push_program(prog, word)) {
      diag_error(lv.lines[i].lineno, "out of memory");
      break;
    }

    pc += isize(&lv.lines[i]);
  }

  free_linevec(&lv);
  symtab_free(&sym);

  return diag_count();
}
