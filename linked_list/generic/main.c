// Copyright (c) 2026 Hayes
// SPDX-License-Identifier: MIT

#include "linked_list.h"
#include <stdlib.h>

int main(void)
{
    Node *int_list = NULL;

    for (int i = 0; i < 4; i++) {
        int *data = malloc(sizeof(int));
        *data = i;
        int_list = push_front(int_list, data);
    }

    for (int i = -1; i > -4; i--) {
        int *data = malloc(sizeof(int));
        *data = i;
        int_list = push_back(int_list, data);
    }

    int *data = malloc(sizeof(int));
    *data = 2;
    int_list = remove_data(int_list, data, cmp_int, free);
    *data = -2;
    int_list = remove_data(int_list, data, cmp_int, free);
    free(data);

    int_list = reverse_list(int_list);
    print_list(int_list, print_int);

    int_list = reverse_list(int_list);
    print_list(int_list, print_int);

    free_list(int_list, free);

    return 0;
}