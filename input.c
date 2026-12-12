#include <limits.h>
#include <ctype.h>
#include "stack.h"

int read_integer(FILE *file, int *ch, int *value)
{
    int negative = *ch == '-';
    int digit, number = 0;
    int limit = negative ? INT_MIN : -INT_MAX;

    if (*ch == '-' || *ch == '+')
        *ch = fgetc(file);
    if (!isdigit(*ch))
        return 0;

    while (isdigit(*ch)) {
        digit = *ch - '0';
        if (number < (limit + digit) / 10)
            return 0;
        number = number * 10 - digit;
        *ch = fgetc(file);
    }
    if (*ch != EOF && !isspace(*ch))
        return 0;
    *value = negative ? number : -number;
    return 1;
}

int read_stack(FILE *file, OBJ **top)
{
    int ch = fgetc(file);
    int number;
    OBJ *node;
    *top = NULL;
    if (ch == EOF)
        return ferror(file) ? ERROR_INPUT : END_INPUT;

    while (ch != '\n' && ch != EOF) {
        if (isspace(ch)) {
            ch = fgetc(file);
            continue;
        }
        if (!read_integer(file, &ch, &number)) {
            while (ch != '\n' && ch != EOF)
                ch = fgetc(file);
            free_stack(top);
            return ferror(file) ? ERROR_INPUT : INVALID;
        }
        node = push(*top, number);
        if (node == NULL) {
            free_stack(top);
            return ERROR_INPUT;
        }
        *top = node;
    }
    if (ferror(file)) {
        free_stack(top);
        return ERROR_INPUT;
    }
    if (*top == NULL)
        return INVALID;

    *top = reverse_stack(*top);
    return OK;
}

int read_number(int *value)
{
    OBJ *top = NULL;
    int status = read_stack(stdin, &top);
    if (status != OK)
        return status;
    if (top->next != NULL)
        status = INVALID;
    else
        *value = top->data;
    free_stack(&top);
    return status;
}
