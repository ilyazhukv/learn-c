// Copyright (c) 2026 Hayes
// SPDX-License-Identifier: MIT

#include "linked_list.h"
#include <stdio.h>

// CMP GENERIC
int cmp_char(const void *a, const void *b)
{
    return *(const char *)a == *(const char *)b ? 0 : 1;
}

int cmp_int(const void *a, const void *b)
{
    return *(const int *)a == *(const int *)b ? 0 : 1;
}

int cmp_float(const void *a, const void *b)
{
    return *(const float *)a == *(const float *)b ? 0 : 1;
}

int cmp_double(const void *a, const void *b)
{
    return *(const double *)a == *(const double *)b ? 0 : 1;
}

// PRINT GENERIC
void print_char(const void *data)
{
    printf("%c -> ", *(const char *)data);
}

void print_int(const void *data)
{
    printf("%d -> ", *(const int *)data);
}

void print_float(const void *data)
{
    printf("%f -> ", *(const float *)data);
}

void print_double(const void *data)
{
    printf("%lf -> ", *(const double *)data);
}
