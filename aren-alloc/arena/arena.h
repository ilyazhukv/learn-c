#ifndef ARENA_H
#define ARENA_H

#include <stddef.h>
#include <stdint.h>

typedef struct {
    uint8_t *buf;
    size_t cap;
    size_t offset;
} Arena;

void arena_init(Arena *a, void *buf, size_t cap);
void *arena_alloc(Arena *a, size_t size, size_t align);
void arena_reset(Arena *a);

size_t arena_used(const Arena *a);
size_t arena_remaining(const Arena *a);

#define ARENA_NEW(a, count, T) ((T*)arena_alloc((a), (sizeof(T) * (count)), _Alignof(T)))

#endif
