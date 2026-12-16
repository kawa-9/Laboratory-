#include <stdlib.h>
#include "stack.h"

typedef struct Node {
    int value;
    struct Node *next;
} StackNode;

/* Выделяет память для одного узла и записывает в него число. */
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

/* Добавляет число на вершину стека. */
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

/* Снимает вершину, записывает её число в value и возвращает 1 при успехе. */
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

/* Перекладывает все значения в другой стек в обратном порядке. */
void transfer(Stack *from, Stack *to)
{
    int value;
    while (pop(from, &value))
        push(to, value);
}

/* Снимает все элементы и освобождает память. */
void free_stack(Stack *stack)
{
    int value;
    while (pop(stack, &value)) {
    }
}

/* Копирует значения в пустой стек и восстанавливает исходный порядок. */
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

/* Получает число по индексу от вершины и восстанавливает стек. */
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
