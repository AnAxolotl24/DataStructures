#ifndef LEN_STRING_H
#define LEN_STRING_H

#include <stdio.h>
#include <stdlib.h>

typedef struct cString{
    char* string;
    size_t length;
} cString;

cString* cString_initialization(char* str);
void cString_free(cString* str);
void cString_copy(cString* str1, cString* str2);
void cString_replace(cString* str, char* rep);
int cString_is_similar(cString* str1, cString* str2);
size_t cString_get_length(cString* str);
char* cString_get_str(cString* str);
int cString_is_empty(cString* str);
char cString_get_at(cString* str, size_t k);
void cString_caesar(cString* str, int n);
int cString_is_palindrome(cString* str);
void cString_display(cString* str);

#endif