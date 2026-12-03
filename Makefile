# HW1 - POSIX threads prime counting
#
#   make            build everything into bin/
#   make test       check your answers against the sequential version
#   make bench      measure run times  -> results/timings.csv
#   make plot       draw speedup plot  -> results/speedup.png
#   make race       look for data races with Valgrind Helgrind (slow, small N)
#   make clean      remove bin/

CC      ?= gcc
CFLAGS  ?= -O2 -Wall -Wextra -std=gnu11 -pthread
LDFLAGS ?= -pthread
BIN     := bin

PROGS    := $(BIN)/primes_seq $(BIN)/primes_block $(BIN)/primes_dynamic
EXAMPLES := $(BIN)/hello_pthreads $(BIN)/race_demo

.PHONY: all test bench plot race clean

all: $(PROGS) $(EXAMPLES)

$(BIN):
	mkdir -p $(BIN)

$(BIN)/%: src/%.c src/common.h | $(BIN)
	$(CC) $(CFLAGS) -o $@ $< $(LDFLAGS)

$(BIN)/%: examples/%.c | $(BIN)
	$(CC) $(CFLAGS) -o $@ $< $(LDFLAGS)

test: all
	bash tests/check.sh

bench: all
	bash scripts/benchmark.sh

plot:
	python3 scripts/plot_speedup.py

race: all
	valgrind --tool=helgrind --error-exitcode=1 ./$(BIN)/primes_block 20000 4
	valgrind --tool=helgrind --error-exitcode=1 ./$(BIN)/primes_dynamic 20000 4 100

clean:
	rm -rf $(BIN)
