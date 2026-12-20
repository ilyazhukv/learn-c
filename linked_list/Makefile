# Copyright (c) 2026 Hayes
# SPDX-License-Identifier: MIT

CC := clang
CFLAGS := -Wall -Wextra -Werror -g
CFILES := $(wildcard generic/*.c)
TARGET := bin/linked_list
ASAN := bin/linked_list-asan

all: $(TARGET) $(ASAN)

$(TARGET) $(ASAN): $(CFILES)
	@mkdir -p bin
	$(CC) $(CFLAGS) $^ -o $@

run: $(TARGET)
	./$(TARGET)

$(ASAN): CFLAGS += -fsanitize=address,undefined
asan: $(ASAN)
	./$(ASAN)

valgrind: $(TARGET)
	valgrind ./$(TARGET)

clean:
	rm -rf bin

.PHONY: all run asan valgrind clean
