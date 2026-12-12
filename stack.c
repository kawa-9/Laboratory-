#include <stdlib.h>
#include "stack.h"

OBJ *push(OBJ *top, int data)
{
    OBJ *node = calloc(1, sizeof(OBJ));
    if (node == NULL)
        return NULL;
    node->data = data;
    node->next = top;
    return node;
}

OBJ *pop(OBJ *top)
{
    OBJ *next;
    if (top == NULL)
        return NULL;
    next = top->next;
    free(top);
    return next;
}

OBJ *get_element(OBJ *top, int i)
{
    if (i < 0)
        return NULL;
    while (top != NULL && i > 0) {
        top = top->next;
        i--;
    }
    return top;
}

void free_stack(OBJ **top)
{
    while (*top != NULL)
        *top = pop(*top);
}

OBJ *reverse_stack(OBJ *top)
{
    OBJ *result = NULL;
    OBJ *node;
    while (top != NULL) {
        node = top;
        top = top->next;
        node->next = result;
        result = node;
    }
    return result;
}

OBJ *copy_stack(OBJ *top)
{
    OBJ *copy = NULL;
    OBJ *node;
    while (top != NULL) {
        node = push(copy, top->data);
        if (node == NULL) {
            free_stack(&copy);
            return NULL;
        }
        copy = node;
        top = top->next;
    }
    return reverse_stack(copy);
}

int equal_stacks(OBJ *a, OBJ *b)
{
    while (a != NULL && b != NULL) {
        if (a->data != b->data)
            return 0;
        a = a->next;
        b = b->next;
    }
    return a == NULL && b == NULL;
}
