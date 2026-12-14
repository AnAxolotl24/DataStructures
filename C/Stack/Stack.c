#include "Stack.h"

Stack* stack_initialize(){
    Stack* res = (Stack*)malloc(sizeof(Stack));
    if(res == NULL){
        fprintf(stderr, "Error : couldn't initialize stack, memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    res->size = 0;
    res->head = NULL;
    return res;
}

arr_Stack* arr_stack_initialize(){
    arr_Stack* res = (arr_Stack*)malloc(sizeof(arr_Stack));
    if(res == NULL){
        fprintf(stderr, "Error : couldn't initialize stack, memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    res->stack = (int*)malloc(sizeof(int)*8);
    if(res->stack == NULL){
        fprintf(stderr, "Error : couldn't initialize stack, memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    res->capacity = 8;
    res->size = 0;
    res->index = 0;
    return res;
}

void arr_stack_free(arr_Stack* stk){
    if(stk == NULL){
        return;
    }
    free(stk->stack);
    free(stk);
}

void stack_empty(Stack* stk){
    Node* curr = stk->head;
    Node* prec = NULL;
    while(curr != NULL){
        prec = curr;
        curr = curr->next;
        free(prec);
    }
    stk->size = 0;
    stk->head = NULL;
}

size_t stack_size(Stack* stk){
    return stk->size;
}

int stack_head(Stack* stk){
    if(stk->size == 0){
        fprintf(stderr, "Error : Stack is empty\n");
    }
    return stk->head->val;
}

void stack_push(Stack* stk, int value){
    Node* tmp = (Node*)malloc(sizeof(Node));
    tmp->val = value;
    tmp->next = stk->head;
    stk->head = tmp;
    stk->size++;
}

void stack_pop(Stack* stk){
    if(stk->size == 0){
        fprintf(stderr, "Error : Cannot pop, stack is empty\n");
    }
    Node* tmp = stk->head;
    stk->head = tmp->next;
    free(tmp);
    stk->size--;
}

int stack_is_empty(Stack* stk){
    return stk->size == 0;
}

void stack_print(Stack* stk){
    Node* curr = stk->head;
    if(curr == NULL){
        printf("{}\n");
        return;
    }
    printf("{");
    while(curr->next != NULL){
        printf("%d, ", curr->val);
        curr = curr->next;
    }
    printf("%d}\n", curr->val);
}

int stack_is_same(Stack* stk1, Stack* stk2){
    if(stk1 == stk2){
        return 1;
    }
    if(stk1->size != stk2->size){
        return 0;
    }
    Node* curr1 = stk1->head;
    Node* curr2 = stk2->head;
    while(curr1 != NULL || curr2 != NULL){
        if(curr1->val != curr2->val){
            return 0;
        }
        curr1 = curr1->next;
        curr2 = curr2->next;
    }
    return 1;
}

void stack_free(Stack* stk){
    stack_empty(stk);
    free(stk);
}