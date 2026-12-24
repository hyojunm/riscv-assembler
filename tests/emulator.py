import sys

from unicorn import Uc, UcError, UC_ARCH_RISCV, UC_MODE_RISCV32
from unicorn import riscv_const as rc


BASE     = 0x80000000
MEM_SIZE = 0x10000

ABI  = ['zero', 'ra', 'sp' , 'gp' , 'tp', 't0', 't1', 't2',
        's0'  , 's1', 'a0' , 'a1' , 'a2', 'a3', 'a4', 'a5',
        'a6'  , 'a7', 's2' , 's3' , 's4', 's5', 's6', 's7',
        's8'  , 's9', 's10', 's11', 't3', 't4', 't5', 't6']
REGS = [getattr(rc, f'UC_RISCV_REG_X{i}') for i in range(32)]

OK  = 0
ERR = 1


def run(path):
    code = open(path, 'rb').read()
    uc   = Uc(UC_ARCH_RISCV, UC_MODE_RISCV32)

    uc.mem_map(BASE, MEM_SIZE)
    uc.mem_write(BASE, code)

    for i in range(1, 32):
        uc.reg_write(REGS[i], (i * 0x9e3779b1) & 0xffffffff)

    if code:
        uc.emu_start(BASE, BASE + len(code))

    return [uc.reg_read(r) for r in REGS]


def show(regs):
    for i in range(0, 32, 4):
        print(' '.join(f'x{j:<2}({ABI[j]:>4})={regs[j]:08x}' for j in range(i, i + 4)))


def main():
    if len(sys.argv) not in (2, 3):
        print(__doc__)
        return ERR

    try:
        results = [run(p) for p in sys.argv[1:]]
    except UcError as e:
        print(f'emulation error: {e}', file=sys.stderr)
        return ERR

    if len(results) == 1:
        show(results[0])
        return OK

    a, b = results

    diffs = [i for i in range(32) if a[i] != b[i]]

    for i in diffs:
        print(f'x{i}({ABI[i]}): {a[i]:08x} != {b[i]:08x}')

    return ERR if diffs else OK


sys.exit(main())
