#ifndef ARR_STACK_H
#define ARR_STACK_H

#include <stdio.h>
#include <stdlib.h>

typedef struct ArrStack{
    size_t size;
    size_t capacity;
    int* stack;
} ArrStack;

void arrstack_initialize(ArrStack* stk);
ArrStack* arrstack_pointer_initialize();
void arrstack_free(ArrStack* stk);
void arrstack_pointer_free(ArrStack* stk);
int arrstack_is_empty(const ArrStack* stk);
void arrstack_empty(ArrStack* stk);
void arrstack_reserve(ArrStack* stk, size_t k);
void arrstack_resize(ArrStack* stk);
void arrstack_shrink_to_size(ArrStack* stk);
int arrstack_get_top(const ArrStack* stk);
size_t arrstack_get_size(const ArrStack* stk);
size_t arrstack_get_capacity(const ArrStack* stk);
void arrstack_pop(ArrStack* stk);
void arrstack_push(ArrStack* stk, int x);
void arrstack_display(const ArrStack* stk);
int arrstack_is_similar(const ArrStack* stk1, const ArrStack* stk2);

#endif