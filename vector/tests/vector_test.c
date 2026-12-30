// Copyright (c) 2026 Hayes
// SPDX-License-Identifier: MIT

#include "../src/vector.h"
#include <assert.h>
#include <stdint.h>
#include <stdlib.h>

int main(void) {
    Vector *vec = vec_init(sizeof(int));
    assert(vec != NULL);
    assert(vec->elem_size == sizeof(int));

    assert(vec_get(vec, 0) == NULL);

    vec_free(NULL);

    int load0 = 5;
    assert(vec_push(vec, &load0));
    assert(vec_get(vec, 0) != NULL);
    assert(*(int *)vec_get(vec, 0) == load0);

    int load1 = 10;
    assert(vec_push(vec, &load1));
    assert(vec_get(vec, 1) != NULL);
    assert(*(int *)vec_get(vec, 1) == load1);

    load1 = 15;
    assert(vec_get(vec, 1) != NULL);
    assert(*(int *)vec_get(vec, 1) != load1);

    vec_clear(vec);
    assert(vec_get(vec, 0) == NULL);

    for (size_t i = 0; i < 4096; i++) {
        int *load = malloc(sizeof(int));
        *load = i;
        assert(vec_push(vec, load));
        assert(vec_get(vec, i) != NULL);
        assert(*(int *)vec_get(vec, i) == *load);
        free(load);
    }

    for (int i = 0; i < 4096; i++) {
        assert(vec_get(vec, i) != NULL);
        assert(*(int *)vec_get(vec, i) == i);
    }

    assert(vec->size == 4096);
    assert(vec->capacity == 4096);

    int load2 = 4096;
    assert(vec_push(vec, &load2));
    assert(vec_get(vec, 4096) != NULL);
    assert(*(int *)vec_get(vec, 4096) == load2);

    assert(vec->size == 4097);
    assert(vec->capacity == 8192);

    assert(vec_get(vec, vec->size) == NULL);
    assert(vec_get(vec, SIZE_MAX) == NULL);

    vec_shrink_to_fit(vec);
    assert(vec->size == 4097);
    assert(vec->capacity == vec->size);

    for (int i = 0; i < 4097; i++) {
        assert(vec_get(vec, i) != NULL);
        assert(*(int *)vec_get(vec, i) == i);
    }

    int get = 0;
    assert(vec_pop(vec, &get));
    assert(get != 0);
    assert(get == 4096);
    assert(vec->size == 4096);
    assert(vec->capacity == 4097);

    vec_clear(vec);
    assert(vec->size == 0);
    assert(vec->capacity == 4097);
    
    vec_free(vec);
    vec = NULL;

    return 0;
}
