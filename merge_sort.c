#include <stddef.h>
#include "stack_in_out.h"
#include "merge_sort.h"

void merge(OBJ **result, OBJ **left, OBJ **right){
    OBJ *temp=NULL;
    int l_val,r_val;
    int has_l=stack_pop(left, &l_val) == 0;
    int has_r=stack_pop(right, &r_val) == 0;
    while (has_l && has_r) {
        if (l_val<=r_val) {
            if (stack_push(&temp, l_val) != 0) { memory_error(); }
            has_l=stack_pop(left, &l_val) == 0;
        } else {
            if (stack_push(&temp, r_val) != 0) { memory_error(); }
            has_r=stack_pop(right, &r_val) == 0;
        }
    }
    while (has_l){
        if (stack_push(&temp, l_val) != 0) { memory_error(); }
        has_l=stack_pop(left, &l_val) == 0;
    }
    while (has_r){
        if (stack_push(&temp, r_val) != 0) { memory_error(); }
        has_r=stack_pop(right, &r_val) == 0;
    }
    while (stack_pop(&temp, &l_val) == 0){
        if (stack_push(result, l_val) != 0) { memory_error(); }
    }
}
/// cортировка стека слиянием
void merge_sort(OBJ **top){
    OBJ *left=NULL;
    OBJ *right=NULL;
    int val;

    while (stack_pop(top, &val) == 0){
        if (stack_push(&left, val) != 0) { memory_error(); }
        if (stack_pop(top, &val) == 0){
            if (stack_push(&right, val) != 0) { memory_error(); }
        }
    }

    if (right==NULL){
        if (stack_pop(&left, &val) == 0){
            if (stack_push(top, val) != 0) { memory_error(); }
        }
        return;
    }
    merge_sort(&left);
    merge_sort(&right);
    merge(top,&left,&right);
}
