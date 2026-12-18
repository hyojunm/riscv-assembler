#!/usr/bin/env bash

pass=0
fail=0

for s in tests/asm/*.s; do
  name=$(basename "$s" .s)
  ./rvasm "$s" -o "build/$name.out" 2>/dev/null

  if cmp -s "build/$name.out" "tests/expected/$name.bin"; then
    pass=$((pass+1))
  else
    echo "FAIL: $name"
    fail=$((fail+1))
  fi
done

echo "passed=$pass failed=$fail"
[ "$fail" -eq 0 ]
