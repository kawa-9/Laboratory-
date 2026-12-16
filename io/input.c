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

int read_stack(FILE *file, Stack *top)
{
    int ch = fgetc(file);
    int number;
    Stack temp = {0};
    int any = 0;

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
            free_stack(&temp);
            return ferror(file) ? ERROR_INPUT : INVALID;
        }
        push(&temp, number);
        any = 1;
    }
    if (ferror(file)) {
        free_stack(&temp);
        return ERROR_INPUT;
    }
    if (!any)
        return INVALID;

    transfer(&temp, top);
    return OK;
}

int read_number(int *value)
{
    Stack top = {0};
    int extra;
    int status = read_stack(stdin, &top);
    if (status != OK)
        return status;
    pop(&top, value);
    if (pop(&top, &extra))
        status = INVALID;
    free_stack(&top);
    return status;
}
