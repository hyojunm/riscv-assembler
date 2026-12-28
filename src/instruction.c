#include "rvasm.h"

static const instruction_t INSTRS[] = {
  // R-type
  {"add"   , FMT_R    , 0x33, 0x0, 0x00},
  {"sub"   , FMT_R    , 0x33, 0x0, 0x20},
  {"xor"   , FMT_R    , 0x33, 0x4, 0x00},
  {"or"    , FMT_R    , 0x33, 0x6, 0x00},
  {"and"   , FMT_R    , 0x33, 0x7, 0x00},
  {"sll"   , FMT_R    , 0x33, 0x1, 0x00},
  {"srl"   , FMT_R    , 0x33, 0x5, 0x00},
  {"sra"   , FMT_R    , 0x33, 0x5, 0x20},
  {"slt"   , FMT_R    , 0x33, 0x2, 0x00},
  {"sltu"  , FMT_R    , 0x33, 0x3, 0x00},
  // I-type
  {"addi"  , FMT_I    , 0x13, 0x0, 0   },
  {"xori"  , FMT_I    , 0x13, 0x4, 0   },
  {"ori"   , FMT_I    , 0x13, 0x6, 0   },
  {"andi"  , FMT_I    , 0x13, 0x7, 0   },
  {"slti"  , FMT_I    , 0x13, 0x2, 0   },
  {"sltiu" , FMT_I    , 0x13, 0x3, 0   },
  {"slli"  , FMT_SHIFT, 0x13, 0x1, 0x00},
  {"srli"  , FMT_SHIFT, 0x13, 0x5, 0x00},
  {"srai"  , FMT_SHIFT, 0x13, 0x5, 0x20},
  {"lb"    , FMT_LOAD , 0x03, 0x0, 0   },
  {"lh"    , FMT_LOAD , 0x03, 0x1, 0   },
  {"lw"    , FMT_LOAD , 0x03, 0x2, 0   },
  {"lbu"   , FMT_LOAD , 0x03, 0x4, 0   },
  {"lhu"   , FMT_LOAD , 0x03, 0x5, 0   },
  {"jalr"  , FMT_JUMP , 0x67, 0x0, 0   },
  {"ecall" , FMT_I    , 0x73, 0  , 0   },
  {"ebreak", FMT_I    , 0x73, 0  , 1   },
  // S-type
  {"sb"    , FMT_S    , 0x23, 0x0, 0   },
  {"sh"    , FMT_S    , 0x23, 0x1, 0   },
  {"sw"    , FMT_S    , 0x23, 0x2, 0   },
  // B-type
  {"beq"   , FMT_B    , 0x63, 0x0, 0   },
  {"bne"   , FMT_B    , 0x63, 0x1, 0   },
  {"blt"   , FMT_B    , 0x63, 0x4, 0   },
  {"bge"   , FMT_B    , 0x63, 0x5, 0   },
  {"bltu"  , FMT_B    , 0x63, 0x6, 0   },
  {"bgeu"  , FMT_B    , 0x63, 0x7, 0   },
  // J-type
  {"jal"   , FMT_J    , 0x6f, 0  , 0   },
  // U-type
  {"lui"   , FMT_U    , 0x37, 0  , 0   },
  {"auipc" , FMT_U    , 0x17, 0  , 0   },
};

#define NINSTR (sizeof(INSTRS) / sizeof(INSTRS[0]))

const instruction_t *lookup(const char *m) {
  for (size_t i = 0; i < NINSTR; i++) {
    if (!strcmp(m, INSTRS[i].name)) {
      return &INSTRS[i];
    }
  }

  return NULL;
}

uint32_t isize(const line_t *line) {
  return 4;
}
