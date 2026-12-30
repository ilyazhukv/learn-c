// Copyright (c) 2026 Hayes
// SPDX-License-Identifier: MIT

#include "../generic/linked_list.h"
#include <assert.h>
#include <limits.h>
#include <stdlib.h>

int main(void) {
    Node *list = NULL;

    int *load0 = malloc(sizeof(int));
    *load0 = 0;
    list = push_front(list, load0);
    assert(list->data == load0);

    int *load1 = malloc(sizeof(int));
    *load1 = 1;
    list = push_front(list, load1);
    assert(list->data == load1);
    assert(list->next->data == load0);

    int *load_1 = malloc(sizeof(int));
    *load_1 = -1;
    list = push_back(list, load_1);
    assert(list->next->next->data == load_1);

    int clear_data = 0;
    list = remove_data(list, &clear_data, cmp_int, free);
    assert(list->data == load1);
    assert(list->next->data == load_1);

    free_list(list, free);
    list = NULL;
    
    for (int i = 0; i < 4096; i++) {
        int *load = malloc(sizeof(int));
        *load = i;
        if (i % 2 == 0) {
            list = push_front(list, load);
        } else {
            list = push_back(list, load);
        }
    }

    int counter = 0;
    Node *current = list;
    while (current->next != NULL) {
        current = current->next;
        counter++;
    }
    assert(counter == 4095);

    free_list(list, free);
    list = NULL;

    for (int i = 0; i < 5; i++) {
        int *load = malloc(sizeof(int));
        *load = i;
        list = push_front(list, load);
    }

    int first = 4;
    int midle = 2;
    int last = 0;
    list = remove_data(list, &first, cmp_int, free);
    assert(*(int *)list->data == 3);
    list = remove_data(list, &midle, cmp_int, free);
    list = remove_data(list, &last, cmp_int, free);

    free_list(list, free);
    list = NULL;

    for (int i = 0; i < 2; i++) {
        int *load = malloc(sizeof(int));
        *load = i;
        list = push_front(list, load);
    }

    int delete_data = 0;
    list = remove_data(list, &delete_data, cmp_int, free);
    assert(*(int *)list->data == 1);

    int never_value = INT_MAX;
    list = remove_data(list, &never_value, cmp_int, free);
    assert(*(int *)list->data == 1);

    free_list(list, free);
    list = NULL;

    for (int i = 0; i < 16; i++) {
        int *load = malloc(sizeof(int));
        *load = 8;
        list = push_front(list, load);
    }
    assert(*(int *)list->data == 8);
    assert(*(int *)list->next->data == 8);

    int delete_data1 = 8;
    list = remove_data(list, &delete_data1, cmp_int, free);
    assert(list == NULL);

    free_list(list, free);
    list = NULL;

    for (int i = 0; i < 8192; i++) {
        int *load = malloc(sizeof(int));
        *load = i;
        list = push_front(list, load);
    }

    assert(*(int *)list->data == 8191);
    assert(*(int *)list->next->data == 8190);
    list = reverse_list(list);
    assert(*(int *)list->data == 0);
    assert(*(int *)list->next->data == 1);
    list = reverse_list(list);
    assert(*(int *)list->data == 8191);
    assert(*(int *)list->next->data == 8190);
 
    free_list(list, free);
    
    return 0;
}
