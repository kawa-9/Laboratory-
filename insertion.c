#include "stack.h"

/* Вставляет каждое число на своё место с помощью временного стека. */
void insertion_sort(Stack *stack)
{
    Stack sorted = {0}, moved = {0};
    int value, other;
    while (pop(stack, &value)) {
        while (pop(&sorted, &other)) {
            if (other >= value) {
                push(&sorted, other);
                break;
            }
            push(&moved, other);
        }
        push(&sorted, value);
        transfer(&moved, &sorted);
    }
    transfer(&sorted, &moved);
    transfer(&moved, stack);
}
