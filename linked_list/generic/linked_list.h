/* Copyright (c) 2026 Hayes */
/* SPDX-License-Identifier: MIT */

#ifndef LINKED_LIST_NODE_GENERIC_H
#define LINKED_LIST_NODE_GENERIC_H

typedef struct Node {
    void *data;
    struct Node *next;
} Node;

Node *push_front(Node *head, void *data);
Node *push_back(Node *head, void *data);
Node *remove_data(Node *head, void *data, int (*cmp)(const void *, const void *), void (*free_data)(void *));
Node *reverse_list(Node *head);
void print_list(const Node *head, void (*print_data)(const void *));
void free_list(Node *head, void (*free_data)(void *));

// CMP GENERIC
int cmp_char(const void *a, const void *b);
int cmp_int(const void *a, const void *b);
int cmp_float(const void *a, const void *b);
int cmp_double(const void *a, const void *b);

// PRINT GENERIC
void print_char(const void *data);
void print_int(const void *data);
void print_float(const void *data);
void print_double(const void *data);

#endif
