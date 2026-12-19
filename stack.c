#include <stdlib.h>
#include "stack.h"

// Добавление элемента на вершину стека.
int stack_push(OBJ **top, int value)
{
    if (top == NULL) { return 1; }

    OBJ *item = calloc(1, sizeof(OBJ));
    if (item == NULL) { return 1; }

    item->data = value;
    item->next = *top;
    *top = item;
    return 0;
}

// Извлечение значения верхнего элемента стека.
int stack_pop(OBJ **top, int *value)
{
    if (top == NULL || *top == NULL) { return 1; }

    OBJ *temp = *top;
    if (value != NULL) {
        *value = temp->data;
    }
    *top = temp->next;
    free(temp);
    return 0;
}
