#include <stdio.h>
#include <time.h>
#include "stack.h"
#include "insertion_sort.h"
#include "merge_sort.h"

// Для обоих методов берём одни и те же числа.
static int measure(FILE *result, const char *name, int n, int repeats)
{
    FILE *file = fopen(name, "r");
    if (file == NULL) {
        perror(name);
        return 0;
    }

    double insertion = 0;
    double merge_time = 0;

    for (int i = 0; i < repeats; i++) {
        OBJ *first = NULL;
        OBJ *second = NULL;

        for (int j = 0; j < n; j++) {
            int value;
            if (fscanf(file, "%d", &value) != 1 ||
                stack_push(&first, value) != 0 || stack_push(&second, value) != 0) {
                while (stack_pop(&first, NULL) == 0) {}
                while (stack_pop(&second, NULL) == 0) {}
                fclose(file);
                return 0;
            }
        }

        // Измеряем только время сортировок.
        clock_t start = clock();
        insertion_sort(&first);
        clock_t middle = clock();
        merge_sort(&second);
        clock_t end = clock();

        insertion += middle - start;
        merge_time += end - middle;

        while (stack_pop(&first, NULL) == 0) {}
        while (stack_pop(&second, NULL) == 0) {}
    }
    fclose(file);

    // Количество чисел и среднее время каждого метода в миллисекундах.
    insertion = insertion * 1000 / CLOCKS_PER_SEC / repeats;
    merge_time = merge_time * 1000 / CLOCKS_PER_SEC / repeats;
    return fprintf(result, "%d %.6f %.6f\n", n, insertion, merge_time) > 0;
}

int benchmark(void)
{
    FILE *result = fopen("times.txt", "w");
    if (result == NULL) {
        perror("times.txt");
        return 0;
    }

    // В файле 5000 чисел, поэтому хватает на 99 наборов по 48 чисел.
    for (int n = 4; n <= 48; n += 4) {
        if (!measure(result, "array_5000.txt", n, 99)) {
            fclose(result);
            return 0;
        }
    }

    int ok = measure(result, "array_500.txt", 500, 1)
          && measure(result, "array_1000.txt", 1000, 1)
          && measure(result, "array_2000.txt", 2000, 1)
          && measure(result, "array_3000.txt", 3000, 1)
          && measure(result, "array_4000.txt", 4000, 1)
          && measure(result, "array_5000.txt", 5000, 1);

    if (fclose(result) != 0) { return 0; }
    return ok;
}
