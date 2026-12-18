#include "Arrstack.h"

#define INITIAL_CAPACITY 8

void arrstack_initialize(ArrStack* stk){
    stk->stack = malloc(sizeof(int) * INITIAL_CAPACITY);
    if(stk->stack == NULL){
        fprintf(stderr, "Error, couldn't initialize ArrStack, memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    stk->size = 0;
    stk->capacity = 8;
}

ArrStack* arrstack_pointer_initialize(){
    ArrStack* res = malloc(sizeof(ArrStack));
    if(res == NULL){
        fprintf(stderr, "Error, couldn't initialize ArrStack, memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    res->stack = malloc(sizeof(int) * 8);
    if(res->stack == NULL){
        fprintf(stderr, "Error, couldn't initialize ArrStack, memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    res->size = 0;
    res->capacity = 8;
    return res;
}

void arrstack_free(ArrStack* stk){
    if(stk == NULL){
        fprintf(stderr, "Warning, couldn't free stack, pointer to stack is NULL\n");
        return;
    }
    free(stk->stack);
    stk->stack = NULL;
    stk->size = 0;
    stk->capacity = 0;
}

void arrstack_pointer_free(ArrStack* stk){
    if(stk == NULL){
        fprintf(stderr, "Warning, couldn't free stack, stack is NULL\n");
        return;
    }
    free(stk->stack);
    free(stk);
}

int arrstack_is_empty(const ArrStack* stk){
    if(stk == NULL){
        fprintf(stderr, "Error, couldn't check if stack is empty, pointer to stack is NULL\n");
        exit(EXIT_FAILURE);
    }
    return (stk->size == 0);
}

void arrstack_empty(ArrStack* stk){
    if(stk == NULL){
        fprintf(stderr, "Error, couldn't empty stack, pointer to stack is NULL\n");
        exit(EXIT_FAILURE);
    }
    stk->size = 0;
}

void arrstack_reserve(ArrStack* stk, size_t k){
    if(stk == NULL){
        fprintf(stderr, "Error, couldn't reserve, pointer to stack is NULL\n");
        exit(EXIT_FAILURE);
    }
    if(stk->capacity == k){
        fprintf(stderr, "Warning, reserve function called with given size equal to current capacity\n");
        return;
    }
    int* tmp = malloc(sizeof(int) * k);
    if(tmp == NULL){
        fprintf(stderr, "Error, stack couldn't be resized, memory allocation failed\n");
        return;
    }
    size_t len = 0;
    if(k < stk->size){
        fprintf(stderr, "Warning, size given to reserve is smaller than stack size, data will be lost\n");
        len = k;
    }else{
        len = stk->size;
    }
    for(size_t i = 0; i < len; ++i){
        tmp[i] = stk->stack[i];
    }
    free(stk->stack);
    stk->stack = tmp;
    stk->capacity = k;
    stk->size = len;
}

void arrstack_resize(ArrStack* stk){
    if(stk == NULL){
        fprintf(stderr, "Error, couldn't resize, pointer to stack is NULL\n");
        exit(EXIT_FAILURE);
    }
    arrstack_reserve(stk, stk->capacity*2);
}

void arrstack_shrink_to_size(ArrStack* stk){
    if(stk == NULL){
        fprintf(stderr, "Error, couldn't shrink to size, pointer to stack is NULL\n");
        exit(EXIT_FAILURE);
    }
    arrstack_reserve(stk, stk->size);
}

int arrstack_get_top(const ArrStack* stk){
    if(stk == NULL){
        fprintf(stderr, "Error, couldn't get top element, pointer to stack is NULL\n");
        exit(EXIT_FAILURE);
    }
    if(arrstack_is_empty(stk)){
        fprintf(stderr, "Error, couldn't get top element of stack, stack is empty\n");
        exit(EXIT_FAILURE);
    }
    return stk->stack[stk->size-1];
}

size_t arrstack_get_size(const ArrStack* stk){
    if(stk == NULL){
        fprintf(stderr, "Error, couldn't get size, pointer to stack is NULL\n");
        exit(EXIT_FAILURE);
    }
    return stk->size;
}

size_t arrstack_get_capacity(const ArrStack* stk){
    if(stk == NULL){
        fprintf(stderr, "Error, couldn't get capacity, pointer to stack is NULL\n");
        exit(EXIT_FAILURE);
    }
    return stk->capacity;
}

void arrstack_pop(ArrStack* stk){
    if(stk == NULL){
        fprintf(stderr, "Error, couldn't pop, pointer to stack is NULL\n");
        exit(EXIT_FAILURE);
    }
    if(arrstack_is_empty(stk)){
        fprintf(stderr, "Warning, couldn't pop, stack is empty\n");
        return;
    }
    --(stk->size);
}

void arrstack_push(ArrStack* stk, int x){
    if(stk == NULL){
        fprintf(stderr, "Error, couldn't push, pointer to stack is NULL\n");
        exit(EXIT_FAILURE);
    }
    if(stk->size == stk->capacity){
        arrstack_resize(stk);
    }
    stk->stack[stk->size++] = x;
}

void arrstack_display(const ArrStack* stk){
    if(stk->size == 0){
        printf("[]\n");
        return;
    }
    printf("[");
    for(size_t i = 1; i < stk->size; ++i){
        printf("%d, ", stk->stack[stk->size - i]);
    }
    printf("%d]\n", stk->stack[0]);
}

int arrstack_is_similar(const ArrStack* stk1, const ArrStack* stk2){
    if(stk1->size != stk2->size){
        return 0;
    }
    for(size_t i = 0; i < stk1->size; ++i){
        if(stk1->stack[i] != stk2->stack[i]){
            return 0;
        }
    }
    return 1;
}

int main(void){
    ArrStack* stk = arrstack_pointer_initialize();
    for(int i = 0; i < 16; ++i){
        arrstack_push(stk, i);
    }
    arrstack_display(stk);
    printf("capacity : %lld\n", arrstack_get_capacity(stk));
    arrstack_pointer_free(stk);
    return 0;
}