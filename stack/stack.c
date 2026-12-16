#include <stdlib.h>
#include "stack.h"

struct Node {
    int value;
    struct Node *next;
};

void push(Stack *stack, int value)
{
    struct Node *node = calloc(1, sizeof(*node));
    if (node == NULL) {
        fputs("Недостаточно памяти.\n", stderr);
        exit(EXIT_FAILURE);
    }
    node->value = value;
    node->next = stack->head;
    stack->head = node;
}

int pop(Stack *stack, int *value)
{
    struct Node *node = stack->head;
    if (node == NULL)
        return 0;
    *value = node->value;
    stack->head = node->next;
    free(node);
    return 1;
}

void transfer(Stack *from, Stack *to)
{
    int value;
    while (pop(from, &value))
        push(to, value);
}

void free_stack(Stack *stack)
{
    int value;
    while (pop(stack, &value)) {
    }
}

void copy_stack(Stack *source, Stack *copy)
{
    Stack temp = {0};
    int value;
    transfer(source, &temp);
    while (pop(&temp, &value)) {
        push(source, value);
        push(copy, value);
    }
}

int get_value(Stack *stack, int index, int *value)
{
    Stack temp = {0};
    int item, found = 0;
    while (index >= 0 && pop(stack, &item)) {
        push(&temp, item);
        if (index == 0) {
            *value = item;
            found = 1;
            break;
        }
        index--;
    }
    transfer(&temp, stack);
    return found;
}
