#ifndef STACK_H
#define STACK_H
#include <stdio.h>

typedef struct {
    struct Node *head;
} Stack;

void push(Stack *stack, int value);
int pop(Stack *stack, int *value);
void transfer(Stack *from, Stack *to);
void free_stack(Stack *stack);
void copy_stack(Stack *source, Stack *copy);
int get_value(Stack *stack, int index, int *value);
void insertion_sort(Stack *stack);
void merge_sort(Stack *stack);
int write_stack_to_file(FILE *file, Stack *stack);
void show(Stack *stack);
enum { ERROR_INPUT = -2, INVALID = -1, END_INPUT = 0, OK = 1 };
int read_stack(FILE *file, Stack *stack);
int read_number(int *value);
int show_file(char *name);
int save_result(Stack *stack, int choice);
int stack_menu(void);
int benchmark(void);
#endif
