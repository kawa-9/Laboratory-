#include "stack.h"
#ifdef _WIN32
#include <windows.h>
#endif

int write_stack_to_file(FILE *file, OBJ *top)
{
    while (top != NULL) {
        if (fprintf(file, "%d", top->data) < 0)
            return 0;
        top = top->next;
        if (top != NULL && fputc(' ', file) == EOF)
            return 0;
    }
    return fputc('\n', file) != EOF;
}

void show(OBJ *top)
{
    if (top == NULL)
        puts("Стек пуст.");
    else
        write_stack_to_file(stdout, top);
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

int print_result(FILE *file, char *title, OBJ *top)
{
    puts(title);
    show(top);
    return fprintf(file, "%s\n", title) >= 0 && write_stack_to_file(file, top);
}

int save_result(OBJ *top, int choice)
{
    OBJ *second = NULL;
    FILE *file;
    int ok;

    if (choice == 3) {
        second = copy_stack(top);
        if (second == NULL) {
            free_stack(&top);
            return 0;
        }
    }
    file = fopen("result.tmp", "w");
    if (file == NULL) {
        free_stack(&top);
        free_stack(&second);
        return 0;
    }
    ok = print_result(file, "Исходный ряд:", top);
    if (choice == 2) {
        top = merge_sort(top);
        ok = ok && print_result(file, "Слияние:", top);
    } else {
        top = insertion_sort(top);
        ok = ok && print_result(file, "Прямое включение:", top);
    }
    if (choice == 3) {
        second = merge_sort(second);
        ok = ok && equal_stacks(top, second);
        ok = ok && print_result(file, "Слияние:", second);
    }
    free_stack(&top);
    free_stack(&second);
    if (fclose(file) != 0)
        ok = 0;

#ifdef _WIN32
    if (ok)
        ok = MoveFileExA("result.tmp", "result.txt", MOVEFILE_REPLACE_EXISTING);
#else
    if (ok)
        ok = rename("result.tmp", "result.txt") == 0;
#endif
    if (!ok)
        remove("result.tmp");
    return ok;
}
