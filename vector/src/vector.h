/* Copyright (c) 2026 Hayes */
/* SPDX-License-Identifier: MIT */

#ifndef VECTOR_H
#define VECTOR_H

#include <stdbool.h>
#include <stddef.h>

typedef struct Vector {
    void *data;
    size_t size;
    size_t capacity;
    size_t elem_size;
} Vector;

Vector *vec_init(size_t elem_size);
void vec_free(Vector *vec);

bool vec_push(Vector *vec, const void *data);
bool vec_pop(Vector *vec, void *out);
void *vec_get(const Vector *vec, size_t index);
void vec_clear(Vector *vec);
void vec_shrink_to_fit(Vector *vec);

#endif
