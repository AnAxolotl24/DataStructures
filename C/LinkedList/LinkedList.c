#include "LinkedList.h"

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

static ListNode* node_int(int* value){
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

static ListNode* node_char(char* value){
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

static ListNode* node_float(float* value){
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

void LinkedList_addend(LinkedList* lst, void* value, Type type){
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
    if(lst->tail != NULL){
        lst->tail->next = res;
        lst->tail = res;
    }else{
        lst->head = res;
        lst->tail = res;
    }
    
    ++lst->length;
}

void LinkedList_addfirst(LinkedList* lst, void* value, Type type){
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

static int node_is_similar(ListNode* node1, ListNode* node2){
    if(node1->type != node2->type){
        return 0;
    }else{
        switch(node1->type){
            case INT:
                return ((*(int*)node1->val) == (*(int*)node2->val));
            case CHAR:
                return ((*(char*)node1->val) == (*(char*)node2->val));
            case FLOAT:
                return ((*(float*)node1->val) == (*(float*)node2->val));
            default:
                fprintf(stderr, "Error : couldn't compare node, datatype is not supported\n");
                return 0;
        }
    }
}

int LinkedList_is_similar(LinkedList* lst1, LinkedList* lst2){
    if(lst1->length != lst2->length){
        return 0;
    }
    ListNode* curr1 = lst1->head;
    ListNode* curr2 = lst2->head;
    while(curr1 != NULL && curr2 != NULL){
        if(!node_is_similar(curr1, curr2)){
            return 0;
        }
        curr1 = curr1->next;
        curr2 = curr2->next;
    }
    return (curr1 == curr2);
}

/*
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
*/