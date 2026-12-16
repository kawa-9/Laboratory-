#include <string.h>
#include "stack.h"
#include "menu.h"

int main(int argc, char **argv)
{
    if (argc == 3 && strcmp(argv[1], "--file") == 0)
        return show_file(argv[2]);
    if (argc != 1) {
        fprintf(stderr, "Использование: %s [--file имя_файла]\n", argv[0]);
        return 1;
    }

    return run_menu();
}
