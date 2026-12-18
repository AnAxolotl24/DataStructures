#ifndef NODE_STACK_H
#define NODE_STACK_H

#include <stdlib.h>
#include <stdio.h>

typedef struct StackNode{
    int val;
    struct StackNode* next;
} StackNode;

typedef struct LinkedStack{
    size_t size;
    StackNode* head;
} LinkedStack;

LinkedStack* linkedstack_pointer_initialize();
void linkedstack_initialize(LinkedStack* stk);
void linkedstack_free(LinkedStack* stk);
void linkedstack_pointer_free(LinkedStack* stk);;
void linkedstack_empty(LinkedStack* stk);
size_t linkedstack_size(const LinkedStack* stk);
int linkedstack_head(const LinkedStack* stk);
void linkedstack_push(LinkedStack* stk, int value);
void linkedstack_pop(LinkedStack* stk);
int linkedstack_is_empty(const LinkedStack* stk);
void linkedstack_display(const LinkedStack* stk);
int linkedstack_is_same(const LinkedStack* stk1, const LinkedStack* stk2);
void linkedstack_free(LinkedStack* stk);

#endif