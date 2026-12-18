#include <stdlib.h>
#include "stack.h"

struct StackNode {
    int value;
    StackNode *next;
};

static StackNode *stack_node_create(int value)
{
    StackNode *new_node;

    new_node = malloc(sizeof(StackNode));

    if (new_node == NULL) { return NULL; }

    new_node->value = value;
    new_node->next = NULL;

    return new_node;
}

void stack_push(StackNode **top, int value)
{
    StackNode *new_node;

    new_node = stack_node_create(value);
    if (new_node == NULL) {
        fprintf(stderr, "Недостаточно памяти\n");
        exit(EXIT_FAILURE);
    }

    new_node->next = *top;
    *top = new_node;
}

int stack_pop(StackNode **top, int *value)
{
    StackNode *temp;

    if (top == NULL || *top == NULL) { return 0; }

    temp = *top;
    if (value != NULL) {
        *value = temp->value;
    }
    *top = temp->next;
    free(temp);

    return 1;
}
