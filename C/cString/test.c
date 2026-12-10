#include "cString.h"

void test_is_similar(){
    cString* str1 = cString_initialization("World");
    cString* str2 = cString_initialization("Hello");
    if(cString_is_similar(str1, str2)){
        fprintf(stderr, "Error : is_similar function test failed\n");
        exit(EXIT_FAILURE);
    }
    free(str1->string);
    str1->string = NULL;
    str1->length = 0;
    if(cString_is_similar(str1, str2)){
        fprintf(stderr, "Error : is_similar function test failed\n");
        exit(EXIT_FAILURE);
    }
    str1->string = str2->string;
    str1->length = str2->length;
    if(!(cString_is_similar(str1, str2))){
        fprintf(stderr, "Error : is_similar function test failed\n");
        exit(EXIT_FAILURE);
    }
    free(str1->string);
    free(str1);
    free(str2);
}

void test_copy(){
    cString* str1 = cString_initialization("Hello");
    cString* str2 = cString_initialization("World");
    if(cString_is_similar(str1, str2)){
        fprintf(stderr, "Error : copy function test failed\n");
        exit(EXIT_FAILURE);
    }

    cString_copy(str1, str2);
    if(!(cString_is_similar(str1, str2))){
        fprintf(stderr, "Error : copy function test failed\n");
        exit(EXIT_FAILURE);
    }
    cString_free(str1);
    cString_free(str2);
}

void test_replace(){
    cString* str1 = cString_initialization("Worrld");
    cString* str2 = cString_initialization("Hello");
    cString* str3 = cString_initialization("NULL");
    if(cString_is_similar(str1, str2) || cString_is_similar(str1, str3)){
        fprintf(stderr, "Error : replace function test failed\n");
        exit(EXIT_FAILURE);
    }
    cString_replace(str1, "Hello");
    if(!(cString_is_similar(str1, str2)) || cString_is_similar(str1, str3)){
        fprintf(stderr, "Error : replace function test failed\n");
        exit(EXIT_FAILURE);
    }
    cString_replace(str1, "NULL");
    if(cString_is_similar(str1, str2) || !(cString_is_similar(str1, str3))){
        fprintf(stderr, "Error : replace function test failed\n");
        exit(EXIT_FAILURE);
    }
    cString_free(str1);
    cString_free(str2);
    cString_free(str3);
}

void test_is_empty(){
    cString* str = cString_initialization("Hello");
    if(cString_is_empty(str)){
        fprintf(stderr, "Error : is_empty function test failed\n");
        exit(EXIT_FAILURE);
    }
    free(str->string);
    str->string = NULL;
    if(!(cString_is_empty(str))){
        fprintf(stderr, "Error : is_empty function test failed\n");
        exit(EXIT_FAILURE);
    }
    str->length = 0;
    if(!(cString_is_empty(str))){
        fprintf(stderr, "Error : is_empty function test failed\n");
        exit(EXIT_FAILURE);
    }
    free(str);
}

int main(void){
    test_is_similar();
    test_copy();
    test_replace();
    test_is_empty();
    printf("Hello world!\n");
    return 0;
}