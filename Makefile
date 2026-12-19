CC = gcc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic
CPPFLAGS += -Iinclude
CORE = src/smath.c src/key_setup.c src/iv_setup.c src/LFSR.c src/FSM.c src/gen_key_stream.c src/sosemanuk.c
TESTS = $(wildcard tests/*.c)
.PHONY: all test clean
all: sosemanuk_demo sosemanuk_tests
sosemanuk_demo: $(CORE) src/main.c include/sosemanuk.h
	$(CC) $(CPPFLAGS) $(CFLAGS) $(CORE) src/main.c -o $@
sosemanuk_tests: $(CORE) $(TESTS) include/sosemanuk.h tests/test.h tests/vectors.h
	$(CC) $(CPPFLAGS) $(CFLAGS) $(CORE) $(TESTS) -o $@
test: sosemanuk_tests
	./sosemanuk_tests
clean:
	rm -f sosemanuk_demo sosemanuk_tests
