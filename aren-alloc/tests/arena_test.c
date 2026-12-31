#include "../arena/arena.h"
#include <assert.h>
#include <stdint.h>

int main(void)
{
    unsigned char raw[4096] = {0};

    Arena arena;
    arena_init(&arena, raw, sizeof(raw));

    int *number = ARENA_NEW(&arena, 1, int);
    assert(number != NULL);

    *number = 16;
    assert(*number == 16);

    char *text = ARENA_NEW(&arena, 16, char);
    assert(text != NULL);

    text[0] = 'H';
    text[1] = 'i';
    text[2] = '\0';

    assert(arena_used(&arena) >= sizeof(int) + 16);
    assert(arena_remaining(&arena) < sizeof(raw));

    arena_reset(&arena);
    assert(arena_used(&arena) == 0);

    arena_init(&arena, raw + 1, sizeof(raw) - 1);

    char *symbol = ARENA_NEW(&arena, 1, char);
    assert(symbol != NULL);
    assert(arena_used(&arena) == 1);

    uint64_t *uint64 = ARENA_NEW(&arena, 1, uint64_t);
    assert(uint64 != NULL);
    assert(((uintptr_t)uint64 % _Alignof(uint64_t)) == 0);
    assert(arena_used(&arena) == 15);

    unsigned char *max_bytes = ARENA_NEW(&arena, 4096, unsigned char);
    assert(max_bytes == NULL);
    assert(arena_used(&arena) == 15);

    return 0;
}
