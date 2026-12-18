#ifndef STACK_H
#define STACK_H
#include <stdio.h>

typedef struct StackNode StackNode;

void stack_push(StackNode **top, int value);
int stack_pop(StackNode **top, int *value);
int read_choice(void);
int show_file(int argc, char **argv);
void run_choice(int choice);

#endif
