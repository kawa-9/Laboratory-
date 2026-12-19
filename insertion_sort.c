#include "insertion_sort.h"

/// сортировка прямого включения
void insertion_sort(StackNode **top){
    StackNode *sorted = NULL;
    int current, val;
    while (stack_pop(top, &current)){
        int moved=0;
        while (stack_pop(&sorted, &val)){
            if (val<current){
                stack_push(top,val);
                moved++;
            } else{
                stack_push(&sorted,val);
                break;
            }
        }
        stack_push(&sorted,current);
        while (moved>0){
            stack_pop(top,&val);
            stack_push(&sorted,val);
            moved--;
        }
    }
    // Два переноса сохраняют порядок значений.
    StackNode *temp = NULL;
    while (stack_pop(&sorted, &val)){
        stack_push(&temp, val);
    }
    while (stack_pop(&temp, &val)){
        stack_push(top, val);
    }
}
