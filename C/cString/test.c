#include "cString.h"

void test_is_similar(){
    cString str1 = {.string = "World", .length = 5};
    cString str2 = {.string = "Hello", .length = 5};

    if(cString_is_similar(&str1, &str2)){
        fprintf(stderr, "Error : is_similar function test failed\n");
        exit(EXIT_FAILURE);
    }
    str1.string = NULL;
    str1.length = 0;
    if(cString_is_similar(&str1, &str2)){
        fprintf(stderr, "Error : is_similar function test failed\n");
        exit(EXIT_FAILURE);
    }
    str1.string = str2.string;
    str1.length = str2.length;
    if(!(cString_is_similar(&str1, &str2))){
        fprintf(stderr, "Error : is_similar function test failed\n");
        exit(EXIT_FAILURE);
    }
}

void test_initialization(){
    cString* str1 = cString_initialization("Hello");
    cString* str2 = cString_initialization("World");
    cString res = {.string = "Hello", .length = 5};
    if(cString_is_similar(str2, &res)){
        fprintf(stderr, "Error : initialization function test failed\n");
        exit(EXIT_FAILURE);
    }
    if(!(cString_is_similar(str1, &res))){
        fprintf(stderr, "Error : initialization function test failed\n");
        exit(EXIT_FAILURE);
    }
    cString_free(str1);
    cString_free(str2);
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

void test_get_length(){
    cString* str = cString_initialization("Hello");
    if(str->length != 5){
        fprintf(stderr, "Error : get_length function test failed\n");
        exit(EXIT_FAILURE);
    }
    str->length = 7;
    if(str->length != 7){
        fprintf(stderr, "Error : get_length function test failed\n");
        exit(EXIT_FAILURE);
    }
    str->length = 5;
    cString_free(str);
}

void test_get_string(){
    cString* str1 = cString_initialization("Hello");
    cString* str2 = cString_initialization("World");
    cString* test1 = cString_initialization(cString_get_str(str1));
    cString* test2 = cString_initialization(cString_get_str(str2));
    if(!(cString_is_similar(str1, test1) || cString_is_similar(str1, test2))){
        fprintf(stderr, "Error : get_string function test failed\n");
        exit(EXIT_FAILURE);
    }
    cString_free(str1);
    cString_free(str2);
    cString_free(test1);
    cString_free(test2);
}

void test_get_at(){
    cString* str1 = cString_initialization("Hello");
    cString* str2 = cString_initialization("World");
    if(!(cString_get_at(str1, 2) == 'l' && cString_get_at(str2, 0) == 'W')){
        fprintf(stderr, "Error : get_at function test failed\n");
        exit(EXIT_FAILURE);
    }
    if(!(cString_get_at(str1, str1->length-1) == 'o' && cString_get_at(str2, str2->length-1))){
        fprintf(stderr, "Error : get_at function test failed\n");
        exit(EXIT_FAILURE);
    }
    cString_free(str1);
    cString_free(str2);
}

void test_caesar(){
    cString* str1 = cString_initialization("Hello");
    cString* str2 = cString_initialization("Khoor");
    cString_caesar(str1, 3);
    if(!(cString_is_similar(str1, str2))){
        fprintf(stderr, "Error : is_similar function test failed\n");
        exit(EXIT_FAILURE);
    }
    cString_replace(str2, "Hello");
    cString_caesar(str1, -3);
    if(!(cString_is_similar(str1, str2))){
        fprintf(stderr, "Error : is_similar function test failed\n");
        exit(EXIT_FAILURE);
    }
    cString_free(str1);
    cString_free(str2);
}

void test_is_palindrome(){
    cString* str = cString_initialization("kayak");
    if(!(cString_is_palindrome(str))){
        fprintf(stderr, "Error : is_similar function test failed\n");
        exit(EXIT_FAILURE);
    }
    cString_replace(str, "mont");
    if(cString_is_palindrome(str)){
        fprintf(stderr, "Error : is_similar function test failed\n");
        exit(EXIT_FAILURE);
    }
    cString_free(str);
}

int main(void){
    test_is_similar();
    test_initialization();
    test_copy();
    test_replace();
    test_is_empty();
    test_get_length();
    test_get_string();
    test_get_at();
    test_caesar();
    test_is_palindrome();
    printf("All 'cString' library tests passed\n");
    return 0;
}