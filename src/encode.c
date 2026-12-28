#include "rvasm.h"

uint32_t enc_r(const instruction_t *d, int rd, int rs1, int rs2) {
  return (uint32_t)d->funct7 << 25 |
                         rs2 << 20 |
                         rs1 << 15 |
                   d->funct3 << 12 |
                          rd << 7  |
                          d->opcode;
}

uint32_t enc_i(const instruction_t *d, int rd, int rs1, uint32_t imm12) {
  return (imm12 & 0xfff) << 20 |
                     rs1 << 15 |
               d->funct3 << 12 |
                      rd << 7  |
                      d->opcode;
}

uint32_t enc_s(const instruction_t *d, int rs1, int rs2, uint32_t imm12) {
  return ((imm12 & 0xfff) >> 5) << 25 |
                            rs2 << 20 |
                            rs1 << 15 |
                      d->funct3 << 12 |
                 (imm12 & 0x1f) << 7  |
                             d->opcode;
}

uint32_t enc_b(const instruction_t *d, int rs1, int rs2, uint32_t imm12) {
  return ((imm12 >> 12) & 0x1) << 31 |
         ((imm12 >> 5) & 0x3f) << 25 |
                           rs2 << 20 |
                           rs1 << 15 |
                     d->funct3 << 12 |
          ((imm12 >> 1) & 0xf) << 8  |
         ((imm12 >> 11) & 0x1) << 7  |
                            d->opcode;
}

uint32_t enc_u(const instruction_t *d, int rd, uint32_t imm20) {
  return (imm20 & 0xfffff) << 12 |
                        rd << 7  |
                        d->opcode;
}

uint32_t enc_j(const instruction_t *d, int rd, uint32_t imm20) {
  return  ((imm20 >> 20) & 0x1) << 31 |
         ((imm20 >> 1) & 0x3ff) << 21 |
          ((imm20 >> 11) & 0x1) << 20 |
         ((imm20 >> 12) & 0xff) << 12 |
                             rd << 7  |
                             d->opcode;
}
