// Copyright (c) 2026 Hayes
// SPDX-License-Identifier: MIT

#include "linked_list.h"
#include <stdio.h>

int main(void)
{
    Node *list = NULL;

    list = push_front(list, 0);
    list = push_front(list, 1);
    list = push_front(list, 2);
    list = push_front(list, 3);

    list = push_back(list, -1);
    list = push_back(list, -2);
    list = push_back(list, -3);

    list = remove_value(list, 2);
    list = remove_value(list, -2);

    list = reverse_list(list);
    print_list(list);

    list = reverse_list(list);
    print_list(list);

    free_list(list);

    return 0;
}
