#include <stdio.h>
#include "stack_in_out.h"
#include "stack.h"
#include "insertion_sort.h"
#include "merge_sort.h"
#include <stdlib.h>
#include <ctype.h>
#include <limits.h>
#include <string.h>

int benchmark(void);

void memory_error(void){
    fprintf(stderr, "Недостаточно памяти\n");
    exit(EXIT_FAILURE);
}

static void clear_input(void){
    int ch;
    while ((ch = fgetc(stdin)) != '\n' && ch != EOF){}
}

int read_choice(void){
    int ch = fgetc(stdin);
    if (ch == EOF){
        return 0;
    }
    if (ch == '\n'){
        return -1;
    }
    int end = fgetc(stdin);
    if (end != '\n' && end != EOF){
        clear_input();
        return -1;
    }
    if (ch < '0' || ch > '3'){
        return -1;
    }
    return ch - '0';
}

int show_file(int argc, char **argv){
    for (int i = 1; i + 1 < argc; i++){
        if (strcmp(argv[i], "--file") != 0 || strcmp(argv[i+1], "result.txt") != 0){
            continue;
        }
        FILE *file = fopen("result.txt", "r");
        if (file == NULL){
            perror("result.txt");
            return 1;
        }
        int ch;
        while ((ch = fgetc(file)) != EOF){
            putchar(ch);
        }
        int error = ferror(file);
        fclose(file);
        if (error){
            puts("Ошибка чтения файла");
            return 1;
        }
        return 0;
    }
    puts("Ошибка аргументов: после --file должен быть указан result.txt");
    return 1;
}

/// Читаем по одному числу до конца строки, сразу добавляя его в стек.
static int stack_from_stream(FILE *stream, OBJ **top){
    int ch = fgetc(stream);
    int error = 0;

    while (ch != '\n' && ch != EOF){
        if (isspace(ch)){
            ch = fgetc(stream);
            continue;
        }

        int sign = 1;
        if (ch == '-' || ch == '+'){
            if (ch == '-'){
                sign = -1;
            }
            ch = fgetc(stream);
        }
        if (!isdigit(ch)){
            error = 1;
            break;
        }

        long long number = 0;
        while (isdigit(ch)){
            number = number * 10 + sign * (ch - '0');
            if (number < INT_MIN || number > INT_MAX){
                error = 1;
                break;
            }
            ch = fgetc(stream);
        }
        if (error || (ch != EOF && !isspace(ch))){
            error = 1;
            break;
        }
        if (stack_push(top, (int)number) != 0) { memory_error(); }
    }

    /// При ошибке пропускаем остаток строки и очищаем стек.
    if (error || ferror(stream)){
        while (ch != '\n' && ch != EOF){
            ch = fgetc(stream);
        }
        while (stack_pop(top, NULL) == 0){}
        return 0;
    }
    return *top != NULL;
}

// При переносе во второй стек первым оказывается первое введённое число.
static void write_stack_to_file(FILE *file, OBJ **top){
    OBJ *temp = NULL;
    int value;
    while (stack_pop(top, &value) == 0){
        if (stack_push(&temp, value) != 0) { memory_error(); }
    }
    while (stack_pop(&temp, &value) == 0){
        fprintf(file, "%d%c", value, temp ? ' ' : '\n');
        if (stack_push(top, value) != 0) { memory_error(); }
    }
}

// Отсортированные числа выводим сразу на экран и в файл.
static void show(FILE *file, OBJ **top){
    int value;
    while (stack_pop(top, &value) == 0){
        printf("%d\n", value);
        fprintf(file, "%d%c", value, *top ? ' ' : '\n');
    }
}

void run_choice(int choice){
    if (choice == 3){
        if (!benchmark()){
            puts("Ошибка замеров");
            return;
        }
        if (system("python3 run_benchmark.py") != 0){
            puts("Ошибка построения графика");
        }
        return;
    }

    OBJ *top = NULL;
    if (!stack_from_stream(stdin, &top)){
        puts("Ошибка ввода");
        return;
    }
    FILE *file = fopen("result.txt", "w");
    if (file == NULL){
        perror("result.txt");
        while (stack_pop(&top, NULL) == 0){}
        return;
    }
    fputs("Неотсортированная последовательность\n", file);
    write_stack_to_file(file, &top);

    const char *title;
    if (choice == 1){
        insertion_sort(&top);
        title = "Отсортированная последовательность методом прямого включения";
    } else {
        merge_sort(&top);
        title = "Отсортированная последовательность методом слияния";
    }
    puts(title);
    fprintf(file, "%s\n", title);
    show(file, &top);
    int error = ferror(file);
    if (fclose(file) != 0 || error){
        puts("Ошибка записи файла");
    }
}
