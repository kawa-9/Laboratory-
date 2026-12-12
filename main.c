#include <string.h>
#include "stack.h"
#ifdef _WIN32
#include <windows.h>
#endif

int stack_menu(void)
{
    OBJ *top = NULL, *node;
    int choice, value, status;

    while (1) {
        puts("1 — добавить на вершину, 2 — снять вершину, 3 — получить по индексу, 0 — назад");
        status = read_number(&choice);
        if (status == END_INPUT || status == ERROR_INPUT)
            break;
        if (status != OK || choice < 0 || choice > 3) {
            puts("Выберите пункт от 0 до 3.");
            continue;
        }
        if (choice == 0)
            break;
        if (choice == 1 || choice == 3) {
            puts(choice == 1 ? "Введите число:" : "Введите индекс от 0:");
            status = read_number(&value);
            if (status == END_INPUT || status == ERROR_INPUT)
                break;
            if (status != OK) {
                puts("Введите одно целое число.");
                continue;
            }
        }
        if (choice == 1) {
            node = push(top, value);
            if (node == NULL) {
                status = ERROR_INPUT;
                break;
            }
            top = node;
        } else if (choice == 2) {
            if (top != NULL)
                printf("Удалено: %d\n", top->data);
            top = pop(top);
        } else {
            node = get_element(top, value);
            if (node != NULL)
                printf("Элемент: %d\n", node->data);
            else
                puts("Такого индекса нет.");
        }
        show(top);
    }
    free_stack(&top);
    return status;
}

int main(int argc, char **argv)
{
    OBJ *top = NULL;
    int choice, status;
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    if (argc == 3 && strcmp(argv[1], "--file") == 0)
        return show_file(argv[2]);
    if (argc != 1) {
        fprintf(stderr, "Использование: %s [--file имя_файла]\n", argv[0]);
        return 1;
    }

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
            if (benchmark())
                puts("Готово: times.csv и graph.svg");
            else
                puts("Ошибка замера. Проверьте папку tests и доступ к файлам.");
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
            if (!save_result(top, choice))
                puts("Не удалось сохранить результат.");
            top = NULL;
        }
        puts("Повторить работу? Выберите действие или 0 для выхода.");
    }
    if (status == ERROR_INPUT) {
        fprintf(stderr, "Ошибка чтения или нехватка памяти.\n");
        return 1;
    }
    return 0;
}
