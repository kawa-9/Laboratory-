#ifndef STACK_H
#define STACK_H
#include <stdio.h>

typedef struct Node {
    int value;
    struct Node *next;
} Node;

int push(Node **top, int value);
Node *reverse_stack(Node *top);
void free_stack(Node *top);
int write_stack(FILE *file, const Node *top);
Node *insertion_sort(Node *top);
Node *merge_sort(Node *top);
#endif
