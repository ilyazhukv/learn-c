// Copyright (c) 2026 Hayes
// SPDX-License-Identifier: MIT

#include "vector.h"
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

Vector *vec_init(size_t elem_size)
{
    assert(elem_size != 0);

    if (elem_size == 0) {
        return NULL;
    }

    Vector *vec = malloc(sizeof(Vector));
    if (vec == NULL) {
        return NULL;
    }

    vec->data = NULL;
    vec->size = 0;
    vec->capacity = 0;
    vec->elem_size = elem_size;

    return vec;
}

void vec_free(Vector *vec)
{
    if (vec == NULL) return;
    free(vec->data);
    free(vec);
}

bool vec_push(Vector *vec, const void *data)
{
    assert(vec != NULL);
    assert(data != NULL);

    if (vec == NULL || data == NULL) {
        return false;
    }

    if (vec->size == vec->capacity) {
        size_t new_capacity = vec->capacity ? vec->capacity * 2 : 32;

        void *new_data = realloc(vec->data, new_capacity * vec->elem_size);
        if (new_data == NULL) {
            return false;
        }

        vec->data = new_data;
        vec->capacity = new_capacity;
    }

    char *dest = (char *)vec->data + vec->size * vec->elem_size;
    memcpy(dest, data, vec->elem_size);
    vec->size++;

    return true;
}

bool vec_pop(Vector *vec, void *out)
{
    assert(vec != NULL);

    if (vec == NULL || vec->size == 0) return false;

    if (out != NULL) {
        memcpy(out, (char *)vec->data + (vec->size - 1) * vec->elem_size, vec->elem_size);
    }

    vec->size--;

    return true;
}

void *vec_get(const Vector *vec, size_t index)
{
    assert(vec != NULL);
    if (vec == NULL || index >= vec->size) return NULL;
    return (char *)vec->data + index * vec->elem_size;
}

void vec_clear(Vector *vec)
{
    assert(vec != NULL);
    if (vec == NULL) return;
    vec->size = 0;
}

void vec_shrink_to_fit(Vector *vec)
{
    assert(vec != NULL);

    if (vec == NULL) return;

    if (vec->size == 0) {
        free(vec->data);
        vec->data = NULL;
        vec->capacity = 0;
        return;
    }

    if (vec->capacity > vec->size) {
        void *new_data = realloc(vec->data, vec->size * vec->elem_size);
        if (new_data == NULL) return;
        vec->data = new_data;
        vec->capacity = vec->size;
    }
}
