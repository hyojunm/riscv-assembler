#!/usr/bin/env bash

set -u
cd "$(dirname "$0")/.."

RVASM=./rvasm
LLVM_MC="${LLVM_MC:-llvm-mc}"
LLVM_OBJCOPY="${LLVM_OBJCOPY:-llvm-objcopy}"
OUT=build/test-out

mkdir -p "$OUT"

hex_from_bin() {
  od -An -v -tx4 -w4 "$1" | tr -d ' '
}

normalize_hex() {
  tr 'A-F' 'a-f' < "$1" | sed -e 's/[[:space:]]*$//' -e '/^$/d'
}

if command -v "$LLVM_MC" >/dev/null 2>&1 && command -v "$LLVM_OBJCOPY" >/dev/null 2>&1; then
  have_llvm=1
else
  have_llvm=0
  echo "note: llvm-mc/llvm-objcopy not found; skipping llvm cross-check"
fi

pass=0
fail=0

if [ -t 1 ] && [ -z "${NO_COLOR:-}" ]; then
  GREEN=$'\033[32m'; RED=$'\033[31m'; RESET=$'\033[0m'
else
  GREEN=''; RED=''; RESET=''
fi

good() {
  pass=$((pass + 1))
  printf '%sPASS [%-4s] %s%s\n' "$GREEN" "$1" "$2" "$RESET"
}

bad() {
  fail=$((fail + 1))
  printf '%sFAIL [%-4s] %s%s\n' "$RED" "$1" "$2" "$RESET"
}

show_hex_diff() {
  [ "${VERBOSE:-0}" = 1 ] || return 0
  diff <(xxd "$1") <(xxd "$2") | head -n 10
}

for s in tests/asm/*.s; do
  [ -e "$s" ] || { echo "no tests found in tests/asm/"; exit 1; }

  name=$(basename "$s" .s)
  ref="tests/expected/$name.bin"

  if [ ! -f "$ref" ]; then
    bad "$name" "missing reference $ref (run: make refs)"
    continue
  fi

  if "$RVASM" "$s" -b -o "$OUT/$name.bin" 2>"$OUT/$name.bin.err"; then
    if cmp -s "$OUT/$name.bin" "$ref"; then
      good bin "$name"
    else
      bad bin "$name: bytes differ from GNU as"
      show_hex_diff "$ref" "$OUT/$name.bin"
    fi
  else
    bad bin "$name: rvasm exited nonzero ($(head -n1 "$OUT/$name.bin.err"))"
  fi

  hex_from_bin "$ref" > "$OUT/$name.hex.exp"

  if "$RVASM" "$s" -h -o "$OUT/$name.hex" 2>"$OUT/$name.hex.err"; then
    if diff -q <(normalize_hex "$OUT/$name.hex") "$OUT/$name.hex.exp" >/dev/null; then
      good hex "$name"
    else
      bad hex "$name: hex output differs"
      [ "${VERBOSE:-0}" = 1 ] && diff <(normalize_hex "$OUT/$name.hex") "$OUT/$name.hex.exp" | head -n 10
    fi
  else
    bad hex "$name: rvasm exited nonzero ($(head -n1 "$OUT/$name.hex.err"))"
  fi

  if [ "$have_llvm" = 1 ]; then
    if "$LLVM_MC" -triple=riscv32 -filetype=obj -o "$OUT/$name.llvm.o" "$s" 2>"$OUT/$name.llvm.err" &&
       "$LLVM_OBJCOPY" -O binary --only-section=.text "$OUT/$name.llvm.o" "$OUT/$name.llvm.bin"; then
      if cmp -s "$OUT/$name.llvm.bin" "$ref"; then
        good llvm "$name"
      else
        bad llvm "$name: llvm-mc and GNU as disagree (check your test input)"
      fi
    else
      bad llvm "$name: llvm-mc failed ($(head -n1 "$OUT/$name.llvm.err"))"
    fi
  fi
done

for s in tests/bad/*.s; do
  [ -e "$s" ] || break
  name=$(basename "$s" .s)
  "$RVASM" "$s" -b -o "$OUT/bad_$name.bin" 2>"$OUT/bad_$name.err"
  status=$?
  if [ "$status" -eq 0 ]; then
    bad bad "$name: invalid input was accepted"
  elif grep -qi "sanitizer" "$OUT/bad_$name.err"; then
    bad bad "$name: sanitizer report instead of a clean error"
  else
    good bad "$name"
  fi
done

if [ "$fail" -eq 0 ]; then
  c=$GREEN
else
  c=$RED
fi

echo
printf '%sPASS=%d, FAIL=%d%s\n' "$c" "$pass" "$fail" "$RESET"
[ "$fail" -eq 0 ]
