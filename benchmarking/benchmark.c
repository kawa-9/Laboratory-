#include <time.h>
#include "stack.h"

#define REPEATS 5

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

int draw_plot(FILE *svg, FILE *csv, int method, int base)
{
    int n, x, last_x = 0, tick;
    double a, b, value, y, last_y = 0, maximum = 0;
    char *color = method == 1 ? "#1564ad" : "#00816d";
    char *title = method == 1 ? "Прямое включение" : "Слияние";
    rewind(csv);
    fscanf(csv, "%*s");
    while (fscanf(csv, "%d,%lf,%lf", &n, &a, &b) == 3) {
        value = method == 1 ? a : b;
        if (value > maximum)
            maximum = value;
    }
    if (maximum == 0)
        maximum = 1;
    fprintf(svg, "<text x='106' y='%d' font-size='21' font-weight='bold' fill='%s'>%s · мс</text>\n",
            base - 224, color, title);
    for (tick = 0; tick <= 4; tick++) {
        y = base - tick * 48;
        fprintf(svg, "<path d='M105 %.2f H836' stroke='#d6dfe7'/>"
                "<text x='94' y='%.2f' text-anchor='end'>%.3f</text>\n",
                y, y + 5, maximum * tick / 4);
    }
    rewind(csv);
    fscanf(csv, "%*s");
    while (fscanf(csv, "%d,%lf,%lf", &n, &a, &b) == 3) {
        value = method == 1 ? a : b;
        x = 20 + n / 10;
        y = base - 192 * value / maximum;
        if (last_x != 0)
            fprintf(svg, "<path d='M%d %.2f L%d %.2f' stroke='%s' stroke-width='3'/>",
                    last_x, last_y, x, y, color);
        fprintf(svg, "<circle cx='%d' cy='%.2f' r='5' fill='%s'/>"
                "<text x='%d' y='%d' text-anchor='middle'>%d</text>\n",
                x, y, color, x, base + 23, n);
        last_x = x;
        last_y = y;
    }
    fprintf(svg, "<text x='470' y='%d' text-anchor='middle'>Количество чисел</text>\n", base + 49);
    return last_x != 0 && !ferror(csv) && !ferror(svg);
}

int benchmark(void)
{
    FILE *csv = fopen("times.csv", "w+");
    FILE *svg;
    int ok;
    if (csv == NULL)
        return 0;
    puts("Количество чисел: прямое включение / слияние");
    fprintf(csv, "n,insertion_ms,merge_ms\n");
    ok = measure(csv, "tests/test_1000.txt", 1000)
      && measure(csv, "tests/test_2000.txt", 2000)
      && measure(csv, "tests/test_3000.txt", 3000)
      && measure(csv, "tests/test_4000.txt", 4000)
      && measure(csv, "tests/test_5000.txt", 5000)
      && measure(csv, "tests/test_6000.txt", 6000)
      && measure(csv, "tests/test_7000.txt", 7000)
      && measure(csv, "tests/test_8000.txt", 8000);
    if (!ok || fflush(csv) != 0 || ferror(csv)) {
        fclose(csv);
        return 0;
    }
    svg = fopen("graph.svg", "w");
    if (svg == NULL) {
        fclose(csv);
        return 0;
    }
    fputs("<svg xmlns='http://www.w3.org/2000/svg' width='890' height='745' viewBox='0 0 890 745'>"
          "<rect width='100%' height='100%' fill='white'/>"
          "<g font-family='Arial,sans-serif' font-size='15' fill='#183043'>"
          "<text x='50' y='37' font-size='24' font-weight='bold'>Сортировка стека</text>"
          "<text x='50' y='65'>Среднее за 5 запусков на случайных числах. Шкалы времени различаются.</text>", svg);
    ok = draw_plot(svg, csv, 1, 330) && draw_plot(svg, csv, 2, 650);
    fputs("</g></svg>\n", svg);
    if (fclose(svg) != 0)
        ok = 0;
    fclose(csv);
    return ok;
}
