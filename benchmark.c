#include <time.h>
#include "stack.h"

#define REPEATS 5

/* Замеряет обе сортировки на одном файле и записывает средние времена. */
int measure(FILE *csv, char *path, int n)
{
    FILE *file = fopen(path, "r");
    Stack first = {0}, second = {0};
    int a, b, count;
    clock_t start, middle, finish;
    double insertion = 0, merging = 0;
    int i, ok = 1;
    if (file == NULL)
        return 0;
    for (i = 0; i < REPEATS; i++) {
        rewind(file);
        if (read_stack(file, &first) != OK) {
            ok = 0;
            break;
        }
        copy_stack(&first, &second);
        start = clock();
        insertion_sort(&first);
        middle = clock();
        merge_sort(&second);
        finish = clock();
        if (start == (clock_t)-1 || middle == (clock_t)-1 ||
            finish == (clock_t)-1) {
            ok = 0;
            break;
        }
        count = 0;
        while (pop(&first, &a)) {
            if (!pop(&second, &b) || a != b) {
                ok = 0;
                break;
            }
            count++;
        }
        if (!ok || count != n || pop(&second, &b)) {
            ok = 0;
            break;
        }
        insertion += 1000.0 * (middle - start) / CLOCKS_PER_SEC;
        merging += 1000.0 * (finish - middle) / CLOCKS_PER_SEC;
        free_stack(&first);
        free_stack(&second);
    }
    free_stack(&first);
    free_stack(&second);
    fclose(file);
    if (!ok)
        return 0;
    printf("%d: %.4f мс / %.4f мс\n", n, insertion / REPEATS, merging / REPEATS);
    return fprintf(csv, "%d,%.6f,%.6f\n", n, insertion / REPEATS, merging / REPEATS) > 0;
}

/* Запускает замеры на восьми наборах и сохраняет их в times.csv. */
int benchmark(void)
{
    FILE *csv = fopen("times.csv", "w");
    int ok;
    if (csv == NULL)
        return 0;
    puts("Количество чисел: прямое включение / слияние");
    ok = fputs("n,insertion_ms,merge_ms\n", csv) != EOF
      && measure(csv, "test_1000.txt", 1000)
      && measure(csv, "test_2000.txt", 2000)
      && measure(csv, "test_3000.txt", 3000)
      && measure(csv, "test_4000.txt", 4000)
      && measure(csv, "test_5000.txt", 5000)
      && measure(csv, "test_6000.txt", 6000)
      && measure(csv, "test_7000.txt", 7000)
      && measure(csv, "test_8000.txt", 8000);
    if (fclose(csv) != 0)
        ok = 0;
    return ok;
}
