#ifndef STACK_H
#define STACK_H
#include <stdio.h>

typedef struct tag_obj {
    int data;
    struct tag_obj *next;
} OBJ;

OBJ *push(OBJ *top, int data);
OBJ *pop(OBJ *top);
OBJ *get_element(OBJ *top, int i);
OBJ *reverse_stack(OBJ *top);
OBJ *copy_stack(OBJ *top);
void free_stack(OBJ **top);
OBJ *insertion_sort(OBJ *top);
OBJ *merge_sort(OBJ *top);
int equal_stacks(OBJ *a, OBJ *b);
int write_stack_to_file(FILE *file, OBJ *top);
void show(OBJ *top);

enum { ERROR_INPUT = -2, INVALID = -1, END_INPUT = 0, OK = 1 };
int read_stack(FILE *file, OBJ **top);
int read_number(int *value);
int show_file(char *name);
int save_result(OBJ *top, int choice);
int benchmark(void);
#endif
