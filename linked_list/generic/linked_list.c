// Copyright (c) 2026 Hayes
// SPDX-License-Identifier: MIT

#include "linked_list.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

Node *push_front(Node *head, void *data)
{
    assert(data != NULL);

    if (data == NULL) {
        return head;
    }

    Node *new_node = malloc(sizeof *new_node);
    if (new_node == NULL) {
        return head;
    }

    new_node->data = data;
    new_node->next = head;

    return new_node;
}

Node *push_back(Node *head, void *data)
{
    assert(data != NULL);

    if (data == NULL) {
        return head;
    }

    Node *new_node = malloc(sizeof *new_node);
    if (new_node == NULL) {
        return head;
    }

    new_node->data = data;
    new_node->next = NULL;

    if (head == NULL) {
        return new_node;
    }

    Node *current = head;
    while (current->next != NULL) {
        current = current->next;
    }

    current->next = new_node;

    return head;
}

Node *remove_data(Node *head, void *data, int (*cmp)(const void *, const void *), void (*free_data)(void *))
{
    assert(data != NULL);
    assert(cmp != NULL);

    if (head == NULL || data == NULL || cmp == NULL) {
        return head;
    }

    while (head != NULL && cmp(head->data, data) == 0) {
        Node *next = head->next;
        if (free_data != NULL) {
            free_data(head->data);
        }
        free(head);
        head = next;
    }

    Node *current = head;
    Node *prev = NULL;

    while (current != NULL) {
        if (cmp(current->data, data) == 0) {
            prev->next = current->next;
            if (free_data != NULL) {
                free_data(current->data);
            }
            free(current);
            current = prev->next;
        } else {
            prev = current;
            current = current->next;
        }
    }

    return head;
}

Node *reverse_list(Node *head)
{
    if (head == NULL || head->next == NULL) {
        return head;
    }

    Node *current = head;
    Node *next = NULL;
    Node *prev = NULL;

    while (current != NULL) {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }

    return prev;
}

void print_list(const Node *head, void (*print_data)(const void *))
{
    assert(print_data != NULL);

    if (print_data == NULL) {
        return;
    }

    while (head != NULL) {
        print_data(head->data);
        head = head->next;
    }
    printf("NULL\n");
}

void free_list(Node *head, void (*free_data)(void *))
{
    while (head != NULL) {
        Node *next = head->next;
        if (free_data != NULL) {
            free_data(head->data);
        }
        free(head);
        head = next;
    }
}
