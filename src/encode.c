#include "rvasm.h"

// R-type: funct7[31:25] rs2[24:20] rs1[19:15] funct3[14:12] rd[11:7] opcode[6:0]
uint32_t enc_r(const instruction_t *d, int rd, int rs1, int rs2) {
  return (uint32_t)d->funct7 << 25 |
                         rs2 << 20 |
                         rs1 << 15 |
                   d->funct3 << 12 |
                          rd << 7  |
                          d->opcode;
}

// I-type: imm[31:20] rs1[19:15] funct3[14:12] rd[11:7] opcode[6:0]
uint32_t enc_i(const instruction_t *d, int rd, int rs1, uint32_t imm12) {
  return (imm12 & 0xfff) << 20 |
                     rs1 << 15 |
               d->funct3 << 12 |
                      rd << 7  |
                      d->opcode;
}

// S-type: imm[31:25] rs2[24:20] rs1[19:15] funct3[14:12] imm[11:7] opcode[6:0]
uint32_t enc_s(const instruction_t *d, int rs1, int rs2, uint32_t imm12) {
  return ((imm12 & 0xfff) >> 5) << 25 |
                            rs2 << 20 |
                            rs1 << 15 |
                      d->funct3 << 12 |
                  (imm12 & 0x1f) << 7 |
                             d->opcode;
}
