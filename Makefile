CC       ?= gcc
CSTD     ?= c23
CFLAGS   := -std=$(CSTD) -Wall -Wextra -Wpedantic -g -Iinclude
DEPFLAGS := -MMD -MP
SAN      := -fsanitize=address,undefined

RV           ?= riscv64-linux-gnu-
RVFLAGS      := -march=rv32i -mabi=ilp32
LLVM_MC      ?= llvm-mc
LLVM_OBJCOPY ?= llvm-objcopy

export RV LLVM_MC LLVM_OBJCOPY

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

test-v: rvasm refs
		VERBOSE=1 ./tests/run_tests.sh

tools:
		@missing=0; \
		for t in $(CC) $(RV)as $(RV)objcopy $(RV)objdump $(LLVM_MC) $(LLVM_OBJCOPY) xxd od .venv/bin/python; do \
	    	if ! command -v $$t >/dev/null 2>&1; then \
	        	echo "MISSING  $$t"; \
	        	missing=1; \
	    	fi; \
		done; \
		if [ $$missing -eq 0 ]; then \
	  		echo "All required tools are installed."; \
		else \
	    	exit 1; \
		fi

clean:
		rm -rf build rvasm tests/expected

.PHONY: refs test test-v tools clean

# TODO make lint?

-include $(OBJ:.o=.d)
