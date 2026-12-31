#include "arena.h"
#include <assert.h>

void arena_init(Arena *a, void *buf, size_t cap)
{
    assert(a != NULL);
    assert(buf != NULL);
    assert(cap != 0);

    if (a == NULL) return;

    if (buf == NULL || cap == 0) {
        a->buf = NULL;
        a->cap = 0;
        a->offset = 0;
        return;
    }

    a->buf = (uint8_t *)buf;
    a->cap = cap;
    a->offset = 0;
}

void *arena_alloc(Arena *a, size_t size, size_t align)
{
    assert(a != NULL);
    assert(size != 0);
    assert(align != 0);

    if (a == NULL || size == 0 || align == 0) return NULL;

    uintptr_t base = (uintptr_t)a->buf;
    uintptr_t cur = base + a->offset;
    size_t rem = cur % align;
    if (rem != 0) cur += align - rem;

    size_t new_offset = cur - base;

    if (new_offset >= a->cap || size > a->cap - new_offset) return NULL;

    a->offset = new_offset + size;

    return (void *)(base + new_offset);
}

void arena_reset(Arena *a)
{
    assert(a != NULL);
    if (a == NULL) return;
    a->offset = 0;
}

size_t arena_used(const Arena *a)
{
    assert(a != NULL);
    if (a == NULL) return 0;
    return a->offset;
}

size_t arena_remaining(const Arena *a)
{
    assert(a != NULL);
    if (a == NULL || a->offset >= a->cap) return 0;
    return a->cap - a->offset;
}
