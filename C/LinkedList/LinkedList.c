#include "LinkedList.h"

void LinkedList_initialization(LinkedList* res){
    if(res == NULL){
        fprintf(stderr, "Error, couldn't initialize LinkedList, pointer to LinkedList is NULL\n");
        return;
    }
    res->head = NULL;
    res->tail = NULL;
    res->length = 0;
}

LinkedList* LinkedList_pointer_initialization(){
    LinkedList* res = malloc(sizeof(LinkedList));
    if(res == NULL){
        fprintf(stderr, "Error, couldn't initialize LinkedList pointer, memory allocation failed\n");
        return NULL;
    }
    res->head = NULL;
    res->tail = NULL;
    res->length = 0;
    return res;
}

void LinkedList_free(LinkedList* lst){
    if(lst == NULL){
        fprintf(stderr, "Error, couldn't free LinkedList, pointer to LinkedList is NULL\n");
        return;
    }
    ListNode* curr = lst->head;
    ListNode* prev = NULL;
    while(curr != NULL){
        prev = curr;
        curr = curr->next;
        free(prev);
    }
}

void LinkedList_pointer_free(LinkedList* lst){
    if(lst == NULL){
        fprintf(stderr, "Error, couldn't free LinkedList pointer, pointer to LinkedList is NULL\n");
        return;
    }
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
    ListNode* node = malloc(sizeof(*node));
    if(node == NULL){
        fprintf(stderr, "Error : couldn't make node, memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    node->next = NULL;
    node->type = INT;
    int* val = malloc(sizeof(int));
    if(val == NULL){
        fprintf(stderr, "Error : couldn't make node, memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    *val = *value;
    node->val = val;
    return node;
}

static ListNode* node_char(char* value){
    ListNode* node = malloc(sizeof(*node));
    if(node == NULL){
        fprintf(stderr, "Error : couldn't make node, memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    node->next = NULL;
    node->type = CHAR;
    char* val = malloc(sizeof(char));
    if(val == NULL){
        fprintf(stderr, "Error : couldn't make node, memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    *val = *value;
    node->val = val;
    return node;
}

static ListNode* node_float(float* value){
    ListNode* node = malloc(sizeof(*node));
    if(node == NULL){
        fprintf(stderr, "Error : couldn't make node, memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    node->next = NULL;
    node->type = FLOAT;
    float* val = malloc(sizeof(float));
    if(val == NULL){
        fprintf(stderr, "Error : couldn't make node, memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    *val = *value;
    node->val = val;
    return node;
}

void LinkedList_addend(LinkedList* lst, void* value, Type type){
    if(lst == NULL){
        fprintf(stderr, "Error, couldn't add to end, pointer to LinkedList is NULL\n");
        return;
    }
    if(value == NULL){
        fprintf(stderr, "Error, couldn't add to end, pointer to element to add is NULL\n");
        return;
    }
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
            fprintf(stderr, "Error : cannot add to list, type is not supported\n");
            return;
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
    if(lst == NULL){
        fprintf(stderr, "Error, couldn't add to first, pointer to LinkedList is NULL\n");
        return;
    }
    if(value == NULL){
        fprintf(stderr, "Error, couldn't add to first, pointer to element to add is NULL\n");
        return;
    }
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
            fprintf(stderr, "Error : couldn't add to LinkedList, type is not supported\n");
            return;
    }
    res->next = lst->head;
    lst->head = res;
    ++lst->length;
}

void LinkedList_display(LinkedList* lst){
    if(lst == NULL){
        fprintf(stderr, "Error, couldn't display LinkedList, pointer to LinkedList is NULL\n");
        return;
    }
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
    if(lst == NULL){
        fprintf(stderr, "Error, couldn't get size, pointer to LinkedList is NULL\n");
        exit(EXIT_FAILURE);
    }
    return lst->length;
}

static int node_is_similar(ListNode* node1, ListNode* node2){
    if(node1 == NULL || node2 == NULL){
        fprintf(stderr, "Warning, one or both of the ListNodes pointer given to compare is NULL\n");
        return (node1 == node2);
    }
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
    if(lst1 == NULL || lst2 == NULL){
        fprintf(stderr, "Warning, one or both of the LinkedList pointer given is NULL\n");
        return (lst1 == lst2);
    }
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