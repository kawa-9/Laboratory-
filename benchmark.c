#include <stdio.h>
#include <time.h>
#include "stack.h"
#include "insertion_sort.h"
#include "merge_sort.h"

// Для обоих методов берём одни и те же числа.
static int measure(FILE *result, int n, int repeats)
{
    // Буфер только для имени файла. Числа читаем сразу в стеки.
    char name[32];
    int file_number = n < 500 ? 5000 : n;
    snprintf(name, sizeof(name), "array_%d.txt", file_number);

    FILE *file = fopen(name, "r");
    if (file == NULL) {
        perror(name);
        return 0;
    }

    double insertion = 0;
    double merge_time = 0;

    for (int i = 0; i < repeats; i++) {
        StackNode *first = NULL;
        StackNode *second = NULL;

        for (int j = 0; j < n; j++) {
            int value;
            if (fscanf(file, "%d", &value) != 1) {
                while (stack_pop(&first, NULL)) {}
                while (stack_pop(&second, NULL)) {}
                fclose(file);
                return 0;
            }
            stack_push(&first, value);
            stack_push(&second, value);
        }

        // Измеряем только время сортировок.
        clock_t start = clock();
        insertion_sort(&first);
        clock_t middle = clock();
        merge_sort(&second);
        clock_t end = clock();

        insertion += middle - start;
        merge_time += end - middle;

        while (stack_pop(&first, NULL)) {}
        while (stack_pop(&second, NULL)) {}
    }
    fclose(file);

    // Количество чисел и среднее время каждого метода в миллисекундах.
    double ms = 1000.0 / CLOCKS_PER_SEC / repeats;
    return fprintf(result, "%d %.6f %.6f\n", n, insertion * ms, merge_time * ms) > 0;
}

int benchmark(void)
{
    FILE *result = fopen("times.txt", "w");
    if (result == NULL) {
        perror("times.txt");
        return 0;
    }

    int ok = 1;
    for (int n = 4; n <= 48 && ok; n += 4) {
        ok = measure(result, n, 99);
    }

    if (ok) {
        ok = measure(result, 500, 1);
    }
    for (int n = 1000; n <= 5000 && ok; n += 1000) {
        ok = measure(result, n, 1);
    }

    if (fclose(result) != 0) { return 0; }
    return ok;
}
