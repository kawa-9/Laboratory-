#include <stdlib.h>
#include <string.h>
#include "stack.h"

/* Обрабатывает --file и управляет главным меню. */
int main(int argc, char **argv)
{
    if (argc == 3 && strcmp(argv[1], "--file") == 0)
        return show_file(argv[2]);
    if (argc != 1) {
        fprintf(stderr, "Использование: %s [--file имя_файла]\n", argv[0]);
        return 1;
    }

    Stack top = {0};
    int choice, status;

    while (1) {
        puts("\n1 — Прямое включение\n2 — Слияние\n3 — Оба метода");
        puts("4 — Замеры и графики\n5 — Операции со стеком\n0 — Выход");
        status = read_number(&choice);
        if (status == END_INPUT || status == ERROR_INPUT)
            break;
        if (status != OK || choice < 0 || choice > 5) {
            puts("Выберите пункт от 0 до 5.");
            continue;
        }
        if (choice == 0)
            return 0;
        if (choice == 4) {
            if (!benchmark())
                puts("Ошибка замера. Проверьте тестовые файлы и права доступа.");
            else if (system("python3 plot.py") == 0)
                puts("Готово: times.csv и graph.png");
            else
                puts("Замеры сохранены в times.csv. Для графика проверьте Python 3 и matplotlib.");
        } else if (choice == 5) {
            status = stack_menu();
            if (status == END_INPUT || status == ERROR_INPUT)
                break;
        } else {
            do {
                puts("Введите целые числа через пробел:");
                status = read_stack(stdin, &top);
                if (status == INVALID)
                    puts("Ошибка ввода. Пример: 2 4 1 3 6 4");
            } while (status == INVALID);
            if (status != OK)
                break;
            if (!save_result(&top, choice))
                puts("Не удалось сохранить результат.");
        }
        puts("Повторить работу? Выберите действие или 0 для выхода.");
    }
    if (status == ERROR_INPUT) {
        fprintf(stderr, "Ошибка чтения или нехватка памяти.\n");
        return 1;
    }
    return 0;
}
