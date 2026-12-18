#include "LinkedList.h"

static ListNode* ListNode_initialization(void* x, Type t){
    ListNode* res = (ListNode*)malloc(sizeof(ListNode));
    if(res == NULL){
        fprintf(stderr,"Error : couldn't test is_similar function, memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    res->type = t;
    res->val = x;
    res->next = NULL;
    return res;
}

void test_is_similar(){
    LinkedList* lst1 = LinkedList_pointer_initialization();
    LinkedList* lst2 = LinkedList_pointer_initialization();
    int a = 5;
    float b = 2.5;
    char c = 'c';
    ListNode* t1 = ListNode_initialization(&a, INT);
    ListNode* t2 = ListNode_initialization(&b, FLOAT);
    ListNode* t3 = ListNode_initialization(&c, CHAR);
    lst1->head = t1;
    lst1->tail = t2;
    lst1->length = 2;
    t1->next = t2;
    lst2->head = t1;
    lst2->tail = t2;
    lst2->length = 2;
    if(LinkedList_is_similar(lst1, lst1) == 0){
        fprintf(stderr, "Test similar failed\n");
        exit(EXIT_FAILURE);
    }
    if(LinkedList_is_similar(lst1, lst2) == 0){
        fprintf(stderr, "Test similar failed\n");
        exit(EXIT_FAILURE);
    }
    lst2->head = t3;
    lst2->tail = t3;
    lst2->length = 1;
    if(LinkedList_is_similar(lst1, lst2) == 1){
        fprintf(stderr, "Test similar failed\n");
        exit(EXIT_FAILURE);
    }
    LinkedList_pointer_free(lst1);
    LinkedList_pointer_free(lst2);
}

void test_get_size(){
    LinkedList* lst = LinkedList_pointer_initialization();
    lst->length = 2;
    if(LinkedList_get_size(lst) != 2){
        fprintf(stderr, "Error : get_size function test failed\n");
        exit(EXIT_FAILURE);
    }
    lst->length = 75352742;
    if(LinkedList_get_size(lst) != 75352742){
        fprintf(stderr, "Error : get_size function test failed\n");
        exit(EXIT_FAILURE);
    }
    lst->length = 8268621;
    if(LinkedList_get_size(lst) != 8268621){
        fprintf(stderr, "Error : get_size function test failed\n");
        exit(EXIT_FAILURE);
    }
    lst->length = 32;
    if(LinkedList_get_size(lst) != 32){
        fprintf(stderr, "Error : get_size function test failed\n");
        exit(EXIT_FAILURE);
    }
    LinkedList_pointer_free(lst);
}

void test_add_first(){
    LinkedList* lst1 = LinkedList_pointer_initialization();
    LinkedList* lst2 = LinkedList_pointer_initialization();

    int a = 48;
    int b = 57;
    char c = 'c';
    float d = 23.4;
    ListNode* t1 = ListNode_initialization(&a, INT);
    ListNode* t2 = ListNode_initialization(&b, INT);
    ListNode* t3 = ListNode_initialization(&c, CHAR);
    ListNode* t4 = ListNode_initialization(&d, FLOAT);
    LinkedList_addfirst(lst1, &b, INT);
    LinkedList_addfirst(lst1, &a, INT);
    if(LinkedList_is_similar(lst1, lst2)){
        fprintf(stderr, "Error : add first function test failed\n");
        exit(EXIT_FAILURE);
    }
    lst2->head = t1;
    lst2->tail = t2;
    lst2->length = 2;
    t1->next = t2;
    if(!(LinkedList_is_similar(lst1, lst2))){
        fprintf(stderr, "Error : add first function test failed\n");
        exit(EXIT_FAILURE);
    }
    LinkedList_addfirst(lst1, &c, CHAR);
    LinkedList_addfirst(lst1, &d, FLOAT);
    lst2->head = t4;
    t4->next = t3;
    t3->next = t1;
    lst2->length = 4;
    if(!(LinkedList_is_similar(lst2, lst2))){
        fprintf(stderr, "Error : add first function test failed\n");
        exit(EXIT_FAILURE);
    }
    LinkedList_pointer_free(lst1);
    LinkedList_pointer_free(lst2);
}

void test_add_last(){
    LinkedList* lst1 = LinkedList_pointer_initialization();
    LinkedList* lst2 = LinkedList_pointer_initialization();
    int a = 48;
    int b = 57;
    char c = 'c';
    float d = 23.4;
    ListNode* t1 = ListNode_initialization(&a, INT);
    ListNode* t2 = ListNode_initialization(&b, INT);
    ListNode* t3 = ListNode_initialization(&c, CHAR);
    ListNode* t4 = ListNode_initialization(&d, FLOAT);
    LinkedList_addend(lst1, &b, INT);
    LinkedList_addend(lst1, &a, INT);
    if(LinkedList_is_similar(lst1, lst2)){
        fprintf(stderr, "Error : add last function test failed\n");
        exit(EXIT_FAILURE);
    }
    lst2->head = t2;
    lst2->tail = t1;
    lst2->length = 2;
    t2->next = t1;
    if(!(LinkedList_is_similar(lst1, lst2))){
        fprintf(stderr, "Error : add last function test failed\n");
        exit(EXIT_FAILURE);
    }
    LinkedList_addend(lst1, &c, CHAR);
    LinkedList_addend(lst1, &d, FLOAT);
    lst2->tail = t4;
    t3->next = t4;
    t1->next = t3;
    lst2->length = 4;
    if(!(LinkedList_is_similar(lst2, lst2))){
        fprintf(stderr, "Error : add last function test failed\n");
        exit(EXIT_FAILURE);
    }
    LinkedList_pointer_free(lst1);
    LinkedList_pointer_free(lst2);
}

int main(void){
    test_is_similar();
    test_get_size();
    test_add_first();
    test_add_last();
    printf("All 'LinkedList' library tests passed\n");
    return 0;
}