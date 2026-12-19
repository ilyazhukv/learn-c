/* Copyright (c) 2026 Hayes */
/* SPDX-License-Identifier: MIT */

#ifndef LINKED_LIST_NODE_H
#define LINKED_LIST_NODE_H

typedef struct Node {
    int value;
    struct Node *next;
} Node;

Node *push_front(Node *head, int value);
Node *push_back(Node *head, int value);
Node *remove_value(Node *head, int value);
Node *reverse_list(Node *head);
void print_list(const Node *head);
void free_list(Node *head);

#endif
