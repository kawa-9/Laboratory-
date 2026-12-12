#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "input.h"

static int show_file(const char *name)
{
    FILE *file = fopen(name, "r");
    char *original = NULL, *sorted = NULL;
    int ok;
    if (file == NULL) {
        perror(name);
        return 1;
    }
    ok = read_line(file, &original) == 1 && read_line(file, &sorted) == 1;
    if (ok)
        printf("Исходный ряд: %sОтсортированный ряд: %s", original, sorted);
    else
        fprintf(stderr, "Не удалось прочитать обе строки результата.\n");
    free(original);
    free(sorted);
    fclose(file);
    return !ok;
}

static int save_result(Node *top)
{
    FILE *file = fopen("result.txt", "w");
    int ok;
    if (file == NULL) {
        perror("result.txt");
        free_stack(top);
        return 0;
    }
    ok = write_stack(file, top);
    top = insertion_sort(top);
    if (!write_stack(file, top))
        ok = 0;
    if (fclose(file) != 0)
        ok = 0;
    printf("Отсортированный ряд: ");
    write_stack(stdout, top);
    free_stack(top);
    if (!ok)
        fprintf(stderr, "Ошибка записи result.txt.\n");
    return ok;
}

int main(int argc, char **argv)
{
    char *line, choice, extra;
    Node *top;
    int status, fields;

    if (argc == 3 && strcmp(argv[1], "--file") == 0)
        return show_file(argv[2]);
    if (argc != 1) {
        fprintf(stderr, "Использование: %s [--file имя_файла]\n", argv[0]);
        return 1;
    }
    do {
        puts("Введите целые числа через пробел:");
        status = read_line(stdin, &line);
        if (status <= 0)
            return status < 0;
        status = parse_stack(line, &top);
        free(line);
        if (status < 0) {
            fprintf(stderr, "Недостаточно памяти.\n");
            return 1;
        }
        if (status == 0) {
            puts("Ошибка ввода. Пример: 4 -2 0 4");
            continue;
        }
        if (!save_result(top))
            return 1;
        do {
            puts("Повторить? 1 — да, 0 — выход.");
            status = read_line(stdin, &line);
            if (status <= 0)
                return status < 0;
            fields = sscanf(line, " %c %c", &choice, &extra);
            free(line);
        } while (fields != 1 || (choice != '0' && choice != '1'));
        if (choice == '0')
            break;
    } while (1);
    return 0;
}
