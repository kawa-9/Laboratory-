#include <stdio.h>
#include "stack_in_out.h"

int main(int argc, char **argv){
    if (argc > 1 && show_file(argc, argv) != 0){
        return 1;
    }

    while (!feof(stdin) && !ferror(stdin)) {
        printf("Выберите действие:\n");
        printf("1-сортировка прямым включением\n");
        printf("2-сортировка слиянием\n");
        printf("3-график сравнения сортировок по времени работы\n");
        printf("0-выход\n");
        printf("Ваш выбор: ");
        int choice = read_choice();
        if (choice == -1) {
            printf("Ошибка ввода\n");
            continue;
        }
        if (choice == 0) {
            printf("Выход из программы\n");
            break;
        }
        if (choice == 3) {
            puts("График сравнения сортировок по времени работы");
        } else {
            printf("Введите числа через пробел: ");
        }
        run_choice(choice);
    }
    return 0;
}
