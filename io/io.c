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

int write_stack_to_file(FILE *file, Stack *stack)
{
    Stack temp = {0};
    int value, first = 1, ok = 1;
    while (pop(stack, &value)) {
        if (fprintf(file, first ? "%d" : " %d", value) < 0)
            ok = 0;
        first = 0;
        push(&temp, value);
    }
    transfer(&temp, stack);
    return fputc('\n', file) != EOF && ok;
}

void show(Stack *stack)
{
    int value;
    if (!pop(stack, &value)) {
        puts("Стек пуст.");
        return;
    }
    push(stack, value);
    write_stack_to_file(stdout, stack);
}

int show_file(char *name)
{
    FILE *file = fopen(name, "r");
    int ch, ok;
    if (file == NULL) {
        perror(name);
        return 1;
    }
    ch = fgetc(file);
    if (ch == EOF) {
        fprintf(stderr, "Файл пуст или недоступен для чтения.\n");
        fclose(file);
        return 1;
    }
    while (ch != EOF) {
        if (putchar(ch) == EOF)
            break;
        ch = fgetc(file);
    }
    ok = !ferror(file) && !ferror(stdout);
    fclose(file);
    return !ok;
}

int print_result(FILE *file, char *title, Stack *top)
{
    puts(title);
    show(top);
    return fprintf(file, "%s\n", title) >= 0 && write_stack_to_file(file, top);
}

int save_result(Stack *top, int choice)
{
    Stack second = {0};
    FILE *file;
    int ok;

    if (choice == 3)
        copy_stack(top, &second);
    file = fopen("result.tmp", "w");
    if (file == NULL) {
        free_stack(top);
        free_stack(&second);
        return 0;
    }
    ok = print_result(file, "Исходный ряд:", top);
    if (choice == 2) {
        merge_sort(top);
        ok = ok && print_result(file, "Слияние:", top);
    } else {
        insertion_sort(top);
        ok = ok && print_result(file, "Прямое включение:", top);
    }
    if (choice == 3) {
        merge_sort(&second);
        ok = ok && print_result(file, "Слияние:", &second);
    }
    free_stack(top);
    free_stack(&second);
    if (fclose(file) != 0)
        ok = 0;

    if (ok)
        ok = rename("result.tmp", "result.txt") == 0;
    if (!ok)
        remove("result.tmp");
    return ok;
}
