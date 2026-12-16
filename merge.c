#include "stack.h"

/* Рекурсивно сортирует две части стека и сливает их по возрастанию. */
void merge_sort(Stack *stack)
{
    Stack left = {0}, right = {0}, merged = {0};
    int a, b, have_a, have_b;
    if (!pop(stack, &a))
        return;
    if (!pop(stack, &b)) {
        push(stack, a);
        return;
    }
    push(&left, a);
    push(&right, b);
    while (pop(stack, &a)) {
        push(&left, a);
        if (pop(stack, &b))
            push(&right, b);
    }
    merge_sort(&left);
    merge_sort(&right);
    have_a = pop(&left, &a);
    have_b = pop(&right, &b);
    while (have_a || have_b) {
        if (have_a && (!have_b || a <= b)) {
            push(&merged, a);
            have_a = pop(&left, &a);
        } else {
            push(&merged, b);
            have_b = pop(&right, &b);
        }
    }
    transfer(&merged, stack);
}
