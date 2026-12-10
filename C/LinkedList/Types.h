#ifndef TYPES_H
#define TYPES_H

#include <stdio.h>

typedef enum Type{
    INT,
    UINT,
    INT8,
    UINT8,
    INT16,
    UINT16,
    INT32,
    UINT32,
    INT64,
    UINT64,
    FLOAT,
    DOUBLE,
    CHAR,
    BOOL,
} Type;

int size_of(Type t);

#endif