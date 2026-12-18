#include <stdlib.h>
#include <stdio.h>
#include <assert.h>
#include "NodeStack.h"

void test_similar(){
    LinkedStack* test1 = linkedstack_pointer_initialize();
    LinkedStack* test2 = linkedstack_pointer_initialize();
    LinkedStack* test3 = linkedstack_pointer_initialize();
    linkedstack_push(test1, 2);
    linkedstack_push(test2, 2);
    linkedstack_push(test1, 6);
    linkedstack_push(test2, 6);
    linkedstack_push(test1, 9);
    linkedstack_push(test2, 9);
    linkedstack_push(test3, 2);
    linkedstack_push(test3, 6);
    assert(linkedstack_is_same(test1, test1));
    assert(linkedstack_is_same(test1, test2));
    assert(!linkedstack_is_same(test1, test3));
    linkedstack_pointer_free(test1);
    linkedstack_pointer_free(test2);
    linkedstack_pointer_free(test3);
}

void test_stack_empty(){
    LinkedStack* test = linkedstack_pointer_initialize();
    linkedstack_push(test, 1);
    linkedstack_push(test, 2);
    linkedstack_push(test, 3);
    assert(!(test->head == NULL && test->size == 0));

    linkedstack_empty(test);
    assert((test->head == NULL && test->size == 0));
    linkedstack_pointer_free(test);
}

void test_stack_size(){
    LinkedStack* test = linkedstack_pointer_initialize();
    linkedstack_push(test, 5);
    linkedstack_push(test, 4);
    linkedstack_push(test, 3);
    linkedstack_push(test, 2);
    linkedstack_push(test, 1);
    assert(linkedstack_size(test) == 5);

    linkedstack_empty(test);
    assert(test->size == 0);
    linkedstack_pointer_free(test);
}

void test_stack_head(){
    LinkedStack* test = linkedstack_pointer_initialize();
    linkedstack_push(test, 1);
    assert(linkedstack_head(test) == 1);
    
    linkedstack_push(test, 5);
    assert(linkedstack_head(test) == 5);
    linkedstack_pointer_free(test);
}

void test_stack_pop(){
    LinkedStack* test = linkedstack_pointer_initialize();
    linkedstack_push(test, 25);
    linkedstack_push(test, 50);
    assert(linkedstack_head(test) == 50 && linkedstack_size(test) == 2);

    linkedstack_pop(test);
    assert(linkedstack_head(test) == 25 && linkedstack_size(test) == 1);
    linkedstack_pointer_free(test);
}

void test_stack_is_empty(){
    LinkedStack* test = linkedstack_pointer_initialize();
    assert(linkedstack_is_empty(test) == 1);

    linkedstack_push(test, 5);
    linkedstack_push(test, 7);
    assert(linkedstack_is_empty(test) == 0);

    linkedstack_pop(test);
    assert(linkedstack_is_empty(test) == 0);

    linkedstack_empty(test);
    assert(linkedstack_is_empty(test) == 1);
    linkedstack_pointer_free(test);
}

int main(void){
    test_similar();
    test_stack_empty();
    test_stack_size();
    test_stack_head();
    test_stack_pop();
    test_stack_is_empty();
    printf("All 'stack' library tests passed\n");
    return 0;
}