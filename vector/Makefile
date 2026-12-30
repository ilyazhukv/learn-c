# Copyright (c) 2026 Hayes
# SPDX-License-Identifier: MIT

CC := clang
CFLAGS := -Wall -Wextra -Werror -g
CFILES := $(wildcard src/*.c)
TFILES := $(wildcard tests/*.c)
TARGET := bin/vector
TEST := bin/vector-test
ASAN := bin/vector-asan

all: $(TARGET) $(ASAN)

$(TARGET) $(ASAN): $(CFILES)
	@mkdir -p bin
	$(CC) $(CFLAGS) $^ -o $@

run: $(TARGET)
	./$(TARGET)

test: $(TFILES) src/vector.c
	@mkdir -p bin
	@$(CC) $(CFLAGS) $^ -o $(TEST)
	@./$(TEST)

test-asan: CFLAGS += -fsanitize=address,undefined
test-asan: TEST := bin/vector-test-asan
test-asan: test
	@./$(TEST)

$(ASAN): CFLAGS += -fsanitize=address,undefined
asan: $(ASAN)
	./$(ASAN)

valgrind: $(TARGET)
	valgrind ./$(TARGET)

clean:
	rm -rf bin

.PHONY: all run test asan valgrind clean
