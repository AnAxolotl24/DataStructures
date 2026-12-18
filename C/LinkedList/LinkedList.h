#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include "types.h"
#include <stdlib.h>

typedef struct ListNode{
    void* val;
    Type type;
    struct ListNode* next;
} ListNode;

typedef struct LinkedList{
    ListNode* head;
    ListNode* tail;
    size_t length;
}LinkedList;

void LinkedList_initialization(LinkedList* res);
LinkedList* LinkedList_pointer_initialization();
void LinkedList_free(LinkedList* lst);
void LinkedList_pointer_free(LinkedList* lst);
void LinkedList_free(LinkedList* lst);
void LinkedList_addend(LinkedList* lst, void* value, Type type);
void LinkedList_addfirst(LinkedList* lst, void* value, Type type);
void LinkedList_display(LinkedList* lst);
size_t LinkedList_get_size(LinkedList* lst);
int LinkedList_is_similar(LinkedList* lst1, LinkedList* lst2);

#endif