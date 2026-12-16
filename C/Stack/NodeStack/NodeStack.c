#include "NodeStack.h"

LinkedStack* linkedstack_initialize(){
    LinkedStack* res = malloc(sizeof(LinkedStack));
    if(res == NULL){
        fprintf(stderr, "Error : couldn't initialize stack, memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    res->size = 0;
    res->head = NULL;
    return res;
}

void linkedstack_empty(LinkedStack* stk){
    StackNode* curr = stk->head;
    StackNode* prec = NULL;
    while(curr != NULL){
        prec = curr;
        curr = curr->next;
        free(prec);
    }
    stk->size = 0;
    stk->head = NULL;
}

size_t linkedstack_size(const LinkedStack* stk){
    return stk->size;
}

int linkedstack_head(const LinkedStack* stk){
    if(stk->size == 0){
        fprintf(stderr, "Error : Stack is empty\n");
    }
    return stk->head->val;
}

void linkedstack_push(LinkedStack* stk, int value){
    StackNode* tmp = malloc(sizeof(StackNode));
    tmp->val = value;
    tmp->next = stk->head;
    stk->head = tmp;
    stk->size++;
}

void linkedstack_pop(LinkedStack* stk){
    if(stk->size == 0){
        fprintf(stderr, "Error : Cannot pop, stack is empty\n");
    }
    StackNode* tmp = stk->head;
    stk->head = tmp->next;
    free(tmp);
    stk->size--;
}

int linkedstack_is_empty(const LinkedStack* stk){
    return stk->size == 0;
}

void linkedstack_display(const LinkedStack* stk){
    StackNode* curr = stk->head;
    if(curr == NULL){
        printf("[]\n");
        return;
    }
    printf("[");
    while(curr->next != NULL){
        printf("%d, ", curr->val);
        curr = curr->next;
    }
    printf("%d]\n", curr->val);
}

int linkedstack_is_same(const LinkedStack* stk1, const LinkedStack* stk2){
    if(stk1 == stk2){
        return 1;
    }
    if(stk1->size != stk2->size){
        return 0;
    }
    StackNode* curr1 = stk1->head;
    StackNode* curr2 = stk2->head;
    while(curr1 != NULL || curr2 != NULL){
        if(curr1->val != curr2->val){
            return 0;
        }
        curr1 = curr1->next;
        curr2 = curr2->next;
    }
    return 1;
}

void linkedstack_free(LinkedStack* stk){
    linkedstack_empty(stk);
    free(stk);
}