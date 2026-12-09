#include "types.h"
#include <assert.h>

void test_size_of(){
    assert(size_of(INT8) == 1);
    assert(size_of(INT16) == size_of(UINT16));
    assert(size_of(INT32) == 4);
    assert(size_of(INT64) == 8);
    assert(size_of(CHAR) == sizeof(char));
    assert(size_of(FLOAT) == sizeof(float));
    assert(size_of(INT) == sizeof(int));
    assert(size_of(DOUBLE) == sizeof(double));
    assert(size_of(BOOL) == sizeof(bool));
}

int main(void){
    test_size_of();
    printf("All 'types' library test completed\n");
    return 0;
}