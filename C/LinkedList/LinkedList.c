#include <stdio.h>
#include <stdlib.h>

typedef enum DataType{
    INT,
    CHAR,
    FLOAT,
} DataType;

typedef struct ListNode{
    void* val;
    DataType type;
    struct ListNode* next;
} ListNode;

typedef struct LinkedList{
    ListNode* head;
    ListNode* tail;
    size_t length;
}LinkedList;

LinkedList* LinkedList_initialization(){
    LinkedList* res = (LinkedList*)malloc(sizeof(LinkedList));
    res->head = NULL;
    res->tail = NULL;
    res->length = 0;
    return res;
}

void LinkedList_free(LinkedList* lst){
    ListNode* curr = lst->head;
    ListNode* prev = NULL;
    while(curr != NULL){
        prev = curr;
        curr = curr->next;
        free(prev);
    }
    free(lst);
}

ListNode* node_int(int* value){
    ListNode* node = (ListNode*)malloc(sizeof(*node));
    if(node == NULL){
        fprintf(stderr, "Error : cannot make node, memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    node->next = NULL;
    node->type = INT;
    int* val = (int*)malloc(sizeof(int));
    if(val == NULL){
        fprintf(stderr, "Error : cannot make node, memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    *val = *value;
    node->val = val;
    return node;
}

ListNode* node_char(char* value){
    ListNode* node = (ListNode*)malloc(sizeof(*node));
    if(node == NULL){
        fprintf(stderr, "Error : cannot make node, memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    node->next = NULL;
    node->type = CHAR;
    char* val = (char*)malloc(sizeof(char));
    if(val == NULL){
        fprintf(stderr, "Error : cannot make node, memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    *val = *value;
    node->val = val;
    return node;
}

ListNode* node_float(float* value){
    ListNode* node = (ListNode*)malloc(sizeof(*node));
    if(node == NULL){
        fprintf(stderr, "Error : cannot make node, memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    node->next = NULL;
    node->type = FLOAT;
    float* val = (float*)malloc(sizeof(float));
    if(val == NULL){
        fprintf(stderr, "Error : cannot make node, memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    *val = *value;
    node->val = val;
    return node;
}

void LinkedList_addend(void* value, DataType type, LinkedList* lst){
    ListNode* res = NULL;
    switch(type){
        case INT:
            res = node_int((int*)value);
            break;
        case CHAR:
            res = node_char((char*)value);
            break;
        case FLOAT:
            res = node_float((float*)value);
            break;
        default:
            fprintf(stderr, "Error : cannot add to list, type is not supported \n");
            exit(EXIT_FAILURE);
    }
    lst->tail->next = res;
    lst->tail = res;
    ++lst->length;
}

void LinkedList_addfirst(void* value, DataType type, LinkedList* lst){
    ListNode* res = NULL;
    switch(type){
        case INT:
            res = node_int((int*)value);
            break;
        case CHAR:
            res = node_char((char*)value);
            break;
        case FLOAT:
            res = node_float((float*)value);
            break;
        default:
            fprintf(stderr, "Error : cannot add to list, type is not supported \n");
            exit(EXIT_FAILURE);
    }
    res->next = lst->head;
    lst->head = res;
    ++lst->length;
}

void LinkedList_display(LinkedList* lst){
    ListNode* curr = lst->head;
    printf("[");
    while(curr != NULL){
        switch(curr->type){
            case INT:
                printf("%d, ", *(int*)curr->val);
                break;
            case CHAR:
                printf("%c, ", *(char*)curr->val);
                break;
            case FLOAT:
                printf("%.3f, ", *(float*)curr->val);
                break;
        }
        curr = curr->next;
    }
    printf("]\n");
}

size_t LinkedList_get_size(LinkedList* lst){
    return lst->length;
}

int main(void){
    LinkedList* test = LinkedList_initialization();
    int a = 4;
    float b = 2.75;
    char s = 'c';
    int c = 10;
    LinkedList_addfirst(&a, INT, test);
    LinkedList_addfirst(&b, FLOAT, test);
    LinkedList_addfirst(&s, CHAR, test);
    LinkedList_addfirst(&c, INT, test);
    LinkedList_display(test);
    LinkedList_free(test);
    return 0;
}