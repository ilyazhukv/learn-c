// Copyright (c) 2026 Hayes
// SPDX-License-Identifier: MIT

#include "vector.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    Vector *vec = vec_init(sizeof(char));

    for (int i = 0; i < 5; i++) {
        char *data = malloc(sizeof(char));
        *data = i + 65;
        vec_push(vec, data);
        free(data);
    }

    for (size_t i = 0; i < vec->size; i++) {
        printf("%c ", *(char *)vec_get(vec, i));
    }
    putchar('\n');

    char letter;
    vec_pop(vec, &letter);

    for (size_t i = 0; i < vec->size; i++) {
        printf("%c ", *(char *)vec_get(vec, i));
    }
    putchar('\n');

    printf("%c\n", letter);

    printf("Vec State:\nSize: %ld\nCapacity: %ld\nElem Size: %ld\n", vec->size, vec->capacity, vec->elem_size);
    printf("SizeOfVec: %ld\n", sizeof(*vec));

    vec_shrink_to_fit(vec);

    printf("Vec State:\nSize: %ld\nCapacity: %ld\nElem Size: %ld\n", vec->size, vec->capacity, vec->elem_size);
    printf("SizeOfVec: %ld\n", sizeof(*vec));

    vec_free(vec);

    return 0;
}
