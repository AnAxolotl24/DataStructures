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

LinkedStack* linkedstack_initialize();
void linkedstack_empty(LinkedStack* stk);
size_t linkedstack_size(LinkedStack* stk);
int linkedstack_head(LinkedStack* stk);
void linkedstack_push(LinkedStack* stk, int value);
void linkedstack_pop(LinkedStack* stk);
int linkedstack_is_empty(LinkedStack* stk);
void linkedstack_print(LinkedStack* stk);
int linkedstack_is_same(LinkedStack* stk1, LinkedStack* stk2);
void linkedstack_free(LinkedStack* stk);

#endif