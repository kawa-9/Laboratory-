#include <stddef.h>
#include "stack_in_out.h"
#include "insertion_sort.h"

/// сортировка прямого включения
void insertion_sort(OBJ **top){
    OBJ *sorted = NULL;
    int current, val;
    while (stack_pop(top, &current) == 0){
        int moved=0;
        while (stack_pop(&sorted, &val) == 0){
            if (val<current){
                if (stack_push(top, val) != 0) { memory_error(); }
                moved++;
            } else{
                if (stack_push(&sorted, val) != 0) { memory_error(); }
                break;
            }
        }
        if (stack_push(&sorted, current) != 0) { memory_error(); }
        while (moved>0){
            stack_pop(top, &val);
            if (stack_push(&sorted, val) != 0) { memory_error(); }
            moved--;
        }
    }
    // Два переноса сохраняют порядок значений.
    OBJ *temp = NULL;
    while (stack_pop(&sorted, &val) == 0){
        if (stack_push(&temp, val) != 0) { memory_error(); }
    }
    while (stack_pop(&temp, &val) == 0){
        if (stack_push(top, val) != 0) { memory_error(); }
    }
}
