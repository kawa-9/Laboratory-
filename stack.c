#include <stdlib.h>
#include "stack.h"

int push(Node **top, int value)
{
    Node *node = malloc(sizeof(*node));
    if (node == NULL)
        return 0;
    node->value = value;
    node->next = *top;
    *top = node;
    return 1;
}

Node *reverse_stack(Node *top)
{
    Node *result = NULL;
    while (top != NULL) {
        Node *next = top->next;
        top->next = result;
        result = top;
        top = next;
    }
    return result;
}

void free_stack(Node *top)
{
    while (top != NULL) {
        Node *next = top->next;
        free(top);
        top = next;
    }
}

int write_stack(FILE *file, const Node *top)
{
    while (top != NULL) {
        if (fprintf(file, "%d", top->value) < 0)
            return 0;
        top = top->next;
        if (top != NULL && fputc(' ', file) == EOF)
            return 0;
    }
    return fputc('\n', file) != EOF;
}
