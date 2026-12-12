#include "stack.h"

OBJ *insertion_sort(OBJ *top)
{
    OBJ *sorted = NULL;
    OBJ *current;
    int temp;

    while (top != NULL) {

        current = top;
        top = top->next;
        current->next = sorted;
        sorted = current;

        while (current->next != NULL && current->data > current->next->data) {
            temp = current->data;
            current->data = current->next->data;
            current->next->data = temp;
            current = current->next;
        }
    }
    return sorted;
}

OBJ *merge(OBJ *left, OBJ *right)
{
    OBJ head = {0, NULL};
    OBJ *tail = &head;
    while (left != NULL && right != NULL) {
        if (left->data <= right->data) {
            tail->next = left;
            left = left->next;
        } else {
            tail->next = right;
            right = right->next;
        }
        tail = tail->next;
    }
    if (left != NULL)
        tail->next = left;
    else
        tail->next = right;
    return head.next;
}

OBJ *merge_sort(OBJ *top)
{
    OBJ *slow, *fast, *left, *right;
    if (top == NULL || top->next == NULL)
        return top;

    slow = top;
    fast = top->next;
    while (fast != NULL && fast->next != NULL) {
        slow = slow->next;
        fast = fast->next->next;
    }
    right = slow->next;
    slow->next = NULL;
    left = merge_sort(top);
    right = merge_sort(right);
    return merge(left, right);
}
