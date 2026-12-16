#include <stdlib.h>
#include "stack.h"

typedef struct Node {
    int value;
    struct Node *next;
} StackNode;

static StackNode *stack_node_create(int value)
{
    StackNode *new_node;

    new_node = malloc(sizeof(StackNode));
    if (new_node == NULL)
        return NULL;

    new_node->value = value;
    new_node->next = NULL;

    return new_node;
}

void push(Stack *stack, int value)
{
    StackNode *node = stack_node_create(value);
    if (node == NULL) {
        fputs("Недостаточно памяти.\n", stderr);
        exit(EXIT_FAILURE);
    }
    node->next = stack->head;
    stack->head = node;
}

int pop(Stack *stack, int *value)
{
    StackNode *node = stack->head;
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
