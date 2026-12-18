CC       ?= gcc
CSTD     ?= c23
CFLAGS   := -std=$(CSTD) -Wall -Wextra -Wpedantic -g -Iinclude
DEPFLAGS := -MMD -MP
SAN      := -fsanitize=address,undefined

RV      ?= riscv64-linux-gnu-
RVFLAGS := -march=rv32i -mabi=ilp32

SRC := $(wildcard src/*.c)
OBJ := $(SRC:src/%.c=build/%.o)

rvasm: $(OBJ)
		$(CC) $(CFLAGS) $(SAN) -o $@ $^

build/%.o: src/%.c | build
		$(CC) $(CFLAGS) $(SAN) -c -o $@ $<

build:
		mkdir -p build

refs: $(patsubst tests/asm/%.s,tests/expected/%.bin,$(wildcard tests/asm/*.s))

tests/expected/%.bin: tests/asm/%.s | build
		@mkdir -p tests/expected
		$(RV)as $(RVFLAGS) -o build/$*.o $<
		$(RV)objcopy -O binary -j .text build/$*.o $@

test: rvasm refs
		./tests/run_tests.sh

clean:
		rm -rf build rvasm

.PHONY: refs tests clean

-include $(OBJ:.o=.d)
