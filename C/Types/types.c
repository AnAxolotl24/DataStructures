#include "types.h"

int size_of(Type t){
    switch(t){
        case INT:
            return sizeof(int);
        case UINT:
            return sizeof(int);
        case INT8:
            return 1;
        case UINT8:
            return 1;
        case INT16:
            return 2;
        case UINT16:
            return 2;
        case INT32:
            return 4;
        case UINT32:
            return 4;
        case INT64:
            return 8;
        case UINT64:
            return 8;
        case FLOAT:
            return 4;
        case DOUBLE:
            return 8;
        case CHAR:
            return 1;
        case BOOL:
            return 1;
        default:
            fprintf(stderr, "Error : couldn't get size of type, type is unknown\n");
            return 0;
    }
}