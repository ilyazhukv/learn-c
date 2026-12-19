// Copyright (c) 2026 Hayes
// SPDX-License-Identifier: MIT

#include "linked_list.h"
#include <stdio.h>
#include <stdlib.h>

Node *push_front(Node *head, int value)
{
    Node *new_node = malloc(sizeof *new_node);
    if (new_node == NULL) {
        return head;
    }

    new_node->value = value;
    new_node->next = head;

    return new_node;
}

Node *push_back(Node *head, int value)
{
    Node *new_node = malloc(sizeof *new_node);
    if (new_node == NULL) {
        return head;
    }

    new_node->value = value;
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

Node *remove_value(Node *head, int value)
{
    if (head == NULL) {
        return head;
    }
    
    while (head != NULL && head->value == value) {
        Node *next = head->next;
        free(head);
        head = next;
    }

    Node *current = head;
    Node *prev = NULL;

    while (current != NULL) {
         if (current->value == value) {
             prev->next = current->next;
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

void print_list(const Node *head)
{
    while (head != NULL) {
        printf("%d -> ", head->value);
        head = head->next;
    }
    printf("NULL\n");
}

void free_list(Node *head)
{
    while (head != NULL) {
        Node *next = head->next;
        free(head);
        head = next;
    }
}
