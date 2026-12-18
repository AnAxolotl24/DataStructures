#include "NodeStack.h"

LinkedStack* linkedstack_pointer_initialize(){
    LinkedStack* res = malloc(sizeof(LinkedStack));
    if(res == NULL){
        fprintf(stderr, "Error : couldn't initialize stack, memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    res->size = 0;
    res->head = NULL;
    return res;
}

void linkedstack_initialize(LinkedStack* stk){
    if(stk == NULL){
        fprintf(stderr, "Error : couldn't initialize stack, stack pointer is NULL\n");
        exit(EXIT_FAILURE);
    }
    stk->size = 0;
    stk->head = NULL;
}

void linkedstack_free(LinkedStack* stk){
    if(stk == NULL){
        fprintf(stderr, "Error : couldn't free stack, stack pointer is NULL\n");
        return;
    }
    linkedstack_empty(stk);
    stk->head = NULL;
    stk->size = 0;
}

void linkedstack_pointer_free(LinkedStack* stk){
    if(stk == NULL){
        fprintf(stderr, "Error : couldn't free stack pointer, stack pointer is NULL\n");
        return;
    }
    linkedstack_empty(stk);
    free(stk);
}

void linkedstack_empty(LinkedStack* stk){
    if(stk == NULL){
        fprintf(stderr, "Error : couldn't empty stack, stack pointer is NULL\n");
        return;
    }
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
    if(stk == NULL){
        fprintf(stderr, "Error : couldn't get stack size, stack pointer is NULL\n");
        exit(EXIT_FAILURE);
    }
    return stk->size;
}

int linkedstack_head(const LinkedStack* stk){
    if(stk == NULL){
        fprintf(stderr, "Error : couldn't get stack head, stack pointer is NULL\n");
        exit(EXIT_FAILURE);
    }
    if(stk->size == 0){
        fprintf(stderr, "Error : Stack is empty\n");
        exit(EXIT_FAILURE);
    }
    return stk->head->val;
}

void linkedstack_push(LinkedStack* stk, int value){
    if(stk == NULL){
        fprintf(stderr, "Error : couldn't push w=%d to stack, stack pointer is NULL\n", value);
        return;
    }
    StackNode* tmp = malloc(sizeof(StackNode));
    tmp->val = value;
    tmp->next = stk->head;
    stk->head = tmp;
    stk->size++;
}

void linkedstack_pop(LinkedStack* stk){
    if(stk == NULL){
        fprintf(stderr, "Error : couldn't pop stack, stack pointer is NULL\n");
        return;
    }
    if(stk->size == 0){
        fprintf(stderr, "Error : Cannot pop, stack is empty\n");
    }
    StackNode* tmp = stk->head;
    stk->head = tmp->next;
    free(tmp);
    stk->size--;
}

int linkedstack_is_empty(const LinkedStack* stk){
    if(stk == NULL){
        fprintf(stderr, "Error : couldn't check if stack is empty, stack pointer is NULL\n");
        return 1;
    }
    return stk->size == 0;
}

void linkedstack_display(const LinkedStack* stk){
    if(stk == NULL){
        fprintf(stderr, "Error : couldn't display stack, stack pointer is NULL\n");
        return;
    }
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
    if(stk1 == NULL || stk2 == NULL){
        fprintf(stderr, "Warning : one of the stack pointer is NULL\n");
        return (stk1 == stk2);
    }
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

