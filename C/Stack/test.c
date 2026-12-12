#include <stdlib.h>
#include <stdio.h>
#include <assert.h>
#include "Stack.h"

void test_similar(){
    Stack* test1 = stack_initialize();
    Stack* test2 = stack_initialize();
    Stack* test3 = stack_initialize();
    stack_push(test1, 2);
    stack_push(test2, 2);
    stack_push(test1, 6);
    stack_push(test2, 6);
    stack_push(test1, 9);
    stack_push(test2, 9);
    stack_push(test3, 2);
    stack_push(test3, 6);
    assert(stack_is_same(test1, test1));
    assert(stack_is_same(test1, test2));
    assert(!stack_is_same(test1, test3));
    stack_free(test1);
    stack_free(test2);
    stack_free(test3);
}

void test_stack_empty(){
    Stack* test = stack_initialize();
    stack_push(test, 1);
    stack_push(test, 2);
    stack_push(test, 3);
    assert(!(test->head == NULL && test->size == 0));

    stack_empty(test);
    assert((test->head == NULL && test->size == 0));
    stack_free(test);
}

void test_stack_size(){
    Stack* test = stack_initialize();
    stack_push(test, 5);
    stack_push(test, 4);
    stack_push(test, 3);
    stack_push(test, 2);
    stack_push(test, 1);
    assert(stack_size(test) == 5);

    stack_empty(test);
    assert(test->size == 0);
    stack_free(test);
}

void test_stack_head(){
    Stack* test = stack_initialize();
    stack_push(test, 1);
    assert(stack_head(test) == 1);
    
    stack_push(test, 5);
    assert(stack_head(test) == 5);
    stack_free(test);
}

void test_stack_pop(){
    Stack* test = stack_initialize();
    stack_push(test, 25);
    stack_push(test, 50);
    assert(stack_head(test) == 50 && stack_size(test) == 2);

    stack_pop(test);
    assert(stack_head(test) == 25 && stack_size(test) == 1);
    stack_free(test);
}

void test_stack_is_empty(){
    Stack* test = stack_initialize();
    assert(stack_is_empty(test) == 1);

    stack_push(test, 5);
    stack_push(test, 7);
    assert(stack_is_empty(test) == 0);

    stack_pop(test);
    assert(stack_is_empty(test) == 0);

    stack_empty(test);
    assert(stack_is_empty(test) == 1);
    stack_free(test);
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