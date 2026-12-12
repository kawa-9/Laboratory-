#include <stdlib.h>
#include <time.h>
#include "input.h"

static int measure(const char *line, Node *(*sort)(Node *))
{
    Node *top;
    clock_t start, finish;
    if (parse_stack(line, &top) != 1)
        return 0;
    start = clock();
    top = sort(top);
    finish = clock();
    free_stack(top);
    if (start == (clock_t)-1 || finish == (clock_t)-1)
        return 0;
    printf("%.6f ", 1000.0 * (finish - start) / CLOCKS_PER_SEC);
    return 1;
}

int main(int argc, char **argv)
{
    FILE *file;
    char *line;
    int ok;
    if (argc != 2)
        return 1;
    file = fopen(argv[1], "r");
    if (file == NULL) {
        perror(argv[1]);
        return 1;
    }
    ok = read_line(file, &line) == 1;
    fclose(file);
    if (!ok)
        return 1;
    ok = measure(line, insertion_sort) && measure(line, merge_sort);
    free(line);
    return !ok;
}
