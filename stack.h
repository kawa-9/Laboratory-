#ifndef STACK_H
#define STACK_H

typedef struct OBJ {
    int data;
    struct OBJ *next;
} OBJ;

// 0 — успех, 1 — ошибка или пустой стек при извлечении.
int stack_push(OBJ **top, int value);
int stack_pop(OBJ **top, int *value);

#endif
