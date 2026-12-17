#include <errno.h>
#include <limits.h>
#include <ctype.h>
#include <string.h>
#include "stack.h"

/* Читает одно целое число и проверяет границы int. */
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

/* Читает строку чисел из потока и формирует стек в порядке ввода. */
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

/* Читает из stdin строку с одним целым числом. */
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

/* Записывает числа в поток и восстанавливает порядок стека. */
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

/* Выводит стек на экран или сообщает, что он пуст. */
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

/* Выводит содержимое указанного файла на экран. */
int show_file(char *name)
{
    char *filename = strrchr(name, '/');
    int is_result = strcmp(filename ? filename + 1 : name, "result.txt") == 0;
    FILE *file = fopen(name, "r");
    int ch, ok;
    if (file == NULL) {
        if (is_result && errno == ENOENT)
            fputs("Результатов пока нет. Сначала запустите ./lab3 и выполните сортировку (пункт 1, 2 или 3).\n", stderr);
        else
            perror(name);
        return 1;
    }
    ch = fgetc(file);
    if (ch == EOF) {
        if (is_result && !ferror(file))
            fputs("Файл result.txt пуст. Сначала запустите ./lab3 и выполните сортировку.\n", stderr);
        else
            fputs("Файл пуст или недоступен для чтения.\n", stderr);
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

/* Выводит заголовок и числа на экран и записывает их в файл. */
int print_result(FILE *file, char *title, Stack *top)
{
    puts(title);
    show(top);
    return fprintf(file, "%s\n", title) >= 0 && write_stack_to_file(file, top);
}

/* Записывает исходный ряд и результаты выбранных сортировок. */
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

/* Обрабатывает команды добавления, удаления и просмотра по индексу. */
int stack_menu(void)
{
    Stack top = {0};
    int choice, value, status;

    while (1) {
        puts("1 — добавить на вершину, 2 — снять вершину, 3 — получить по индексу, 0 — назад");
        status = read_number(&choice);
        if (status == END_INPUT || status == ERROR_INPUT)
            break;
        if (status != OK || choice < 0 || choice > 3) {
            puts("Выберите пункт от 0 до 3.");
            continue;
        }
        if (choice == 0)
            break;
        if (choice == 1 || choice == 3) {
            puts(choice == 1 ? "Введите число:" : "Введите индекс от 0:");
            status = read_number(&value);
            if (status == END_INPUT || status == ERROR_INPUT)
                break;
            if (status != OK) {
                puts("Введите одно целое число.");
                continue;
            }
        }
        if (choice == 1) {
            push(&top, value);
        } else if (choice == 2) {
            if (pop(&top, &value))
                printf("Удалено: %d\n", value);
        } else {
            if (get_value(&top, value, &value))
                printf("Элемент: %d\n", value);
            else
                puts("Такого индекса нет.");
        }
        show(&top);
    }
    free_stack(&top);
    return status;
}
