CC := clang
CFLAGS := -std=c23 -Wall -Wextra -Werror -g
CFILES := $(wildcard arena/*.c)
TFILES := $(wildcard tests/*.c)
TARGET := bin/arena-alloc
ASAN := bin/arena-alloc-asan

all: $(TARGET) $(ASAN)

$(TARGET) $(ASAN): $(CFILES) $(TFILES)
	@mkdir -p bin
	$(CC) $(CFLAGS) $^ -o $@

run: $(TARGET)
	@./$(TARGET)

$(ASAN): CFLAGS += -fsanitize=address,undefined
asan: $(ASAN)
	@./$(ASAN)

valgrind: $(TARGET)
	valgrind ./$(TARGET)
	
clean:
	@rm -rf bin

.PHONY: all run asan valgrind clean
