#include "stack.h"
#include "menu.h"

int stack_menu(void)
{
    Stack top = {0};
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
            push(&top, value);
        } else if (choice == 2) {
            if (pop(&top, &value))
                printf("Удалено: %d\n", value);
        } else {
            if (get_value(&top, value, &value))
                printf("Элемент: %d\n", value);
            else
                puts("Такого индекса нет.");
        }
        show(&top);
    }
    free_stack(&top);
    return status;
}

int run_menu(void)
{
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
