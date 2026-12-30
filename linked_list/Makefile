# Copyright (c) 2026 Hayes
# SPDX-License-Identifier: MIT

CC := clang
CFLAGS := -Wall -Wextra -Werror -g
CFILES := $(wildcard generic/*.c)
TFILES := $(wildcard tests/*.c)
TARGET := bin/linked_list
TEST := bin/linked_list-test
ASAN := bin/linked_list-asan

all: $(TARGET) $(ASAN)

$(TARGET) $(ASAN): $(CFILES)
	@mkdir -p bin
	$(CC) $(CFLAGS) $^ -o $@

run: $(TARGET)
	./$(TARGET)

test: generic/linked_list.c generic/linked_list_generic.c $(TFILES)
	@mkdir -p bin
	@$(CC) $(CFLAGS) $^ -o $(TEST)
	@./$(TEST)

test-asan: CFLAGS += -fsanitize=address,undefined
test-asan: TEST := $(TEST)-asan
test-asan: test
	@./$(TEST)
	
$(ASAN): CFLAGS += -fsanitize=address,undefined
asan: $(ASAN)
	./$(ASAN)

valgrind: $(TARGET)
	valgrind ./$(TARGET)

clean:
	rm -rf bin

.PHONY: all run test test-asan asan valgrind clean
