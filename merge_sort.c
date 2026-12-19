#include "merge_sort.h"

void merge(StackNode **result, StackNode **left, StackNode **right){
    StackNode *temp=NULL;
    int l_val,r_val;
    int has_l=stack_pop(left, &l_val);
    int has_r=stack_pop(right, &r_val);
    while (has_l && has_r) {
        if (l_val<=r_val) {
            stack_push(&temp,l_val);
            has_l=stack_pop(left, &l_val);
        } else {
            stack_push(&temp,r_val);
            has_r=stack_pop(right, &r_val);
        }
    }
    while (has_l){
        stack_push(&temp,l_val);
        has_l=stack_pop(left, &l_val);
    }
    while (has_r){
        stack_push(&temp, r_val);
        has_r=stack_pop(right, &r_val);
    }
    while (stack_pop(&temp,&l_val)){
        stack_push(result, l_val);
    }
}
/// cортировка стека слиянием
void merge_sort(StackNode **top){
    StackNode *left=NULL;
    StackNode *right=NULL;
    int val;

    while (stack_pop(top,&val)){
        stack_push(&left,val);
        if (stack_pop(top,&val)){
            stack_push(&right,val);
        }
    }

    if (right==NULL){
        if (stack_pop(&left,&val)){
            stack_push(top,val);
        }
        return;
    }
    merge_sort(&left);
    merge_sort(&right);
    merge(top,&left,&right);
}
