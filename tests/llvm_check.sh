#!/usr/bin/env bash

# usage: tests/llvm_check.sh 'addi x1, x0, 5'

set -euo pipefail

if [ $# -lt 1 ]; then
  echo "usage: $0 'instruction'" >&2
  exit 1
fi

RV="${RV:-riscv64-linux-gnu-}"
line="$*"

echo "== llvm-mc =="
printf '%s\n' "$line" | llvm-mc -triple=riscv32 -show-encoding

echo "== GNU as (bytes, in memory order) =="
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
printf '%s\n' "$line" | "${RV}as" -march=rv32i -mabi=ilp32 -o "$tmp/t.o" -
"${RV}objcopy" -O binary -j .text "$tmp/t.o" "$tmp/t.bin"
xxd -p "$tmp/t.bin"
