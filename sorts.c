#include "stack.h"

Node *insertion_sort(Node *top)
{
    Node head = {0, NULL};  
    while (top != NULL) {
        Node *item = top;
        Node *before = &head;
        top = top->next;
        while (before->next != NULL && before->next->value <= item->value)
            before = before->next;
        item->next = before->next;
        before->next = item;
    }
    return head.next;
}

static Node *merge(Node *left, Node *right)
{
    Node head = {0, NULL};
    Node *tail = &head;
    while (left != NULL && right != NULL) {
        if (left->value <= right->value) {
            tail->next = left;
            left = left->next;
        } else {
            tail->next = right;
            right = right->next;
        }
        tail = tail->next;
    }
    tail->next = left != NULL ? left : right;
    return head.next;
}

Node *merge_sort(Node *top)
{
    Node *middle, *fast, *right;
    if (top == NULL || top->next == NULL)
        return top;

    middle = top;
    fast = top->next;
    while (fast != NULL && fast->next != NULL) {
        middle = middle->next;
        fast = fast->next->next;
    }
    right = middle->next;
    middle->next = NULL;
    return merge(merge_sort(top), merge_sort(right));
}
