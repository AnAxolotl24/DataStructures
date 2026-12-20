#include "DynamicArray.h"

DArray* initialize_array(){
    DArray* res = (DArray*)malloc(sizeof(DArray));
    if(res == NULL){
        fprintf(stderr, "Error : couldn't initialize DArray, memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    res->arr = (int*)malloc(sizeof(int) * 8);
    if(res->arr == NULL){
        fprintf(stderr, "Error : couldn't initialize DArray, memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    res->capacity = 8;
    res->size = 0;
    
    return res;
}

void resize_array(DArray* darr){
    if(darr == NULL){
        fprintf(stderr, "Error : couldn't resize array, dynamic array pointer is NULL\n");
        return;
    }
    int* temp = malloc(sizeof(int) * darr->capacity * 2);
    if(temp == NULL){
        fprintf(stderr, "Error : couldn't resize array, memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    darr->capacity *= 2;
    for(size_t i = 0; i < darr->size; i++){
        temp[i] = darr->arr[i];
    }
    free(darr->arr);
    darr->arr = temp;
}

int get_arr_val(DArray* darr, size_t k){
    if(darr == NULL){
        fprintf(stderr, "Error : couldn't get value, dynamic array pointer is NULL\n");
        exit(EXIT_FAILURE);;
    }
    if(k >= darr->size){
        printf("Error : index out of range\n");
        return -1;
    }
    return darr->arr[k];
}

int get_first_arr(DArray* darr){
    if(darr->size == 0){
        printf("Error : Array is empty\n");
        return -1;
    }else{
        return darr->arr[0];
    }
}

int get_last_arr(DArray* darr){
    if(darr->size == 0){
        printf("Error : Array is empty\n");
        return -1;
    }else{
        return darr->arr[darr->size - 1];
    }
}

void addlast_arr(DArray* darr, int val){
    if(darr->size == darr->capacity){
        resize_array(darr);
        darr->arr[darr->size++] = val;
    }else{
        darr->arr[darr->size++] = val;
    }
}

void pop_back_arr(DArray* darr){
    if(darr->size != 0){
        darr->size--;
    }
}

void set_at_arr(DArray* darr, size_t k, int val){
    if(k > darr->size){
        printf("Error : index is out of range\n");
    }else if(k == darr->size){
        addlast_arr(darr, val);
    }else{
        darr->arr[k] = val;
    }
}

int get_at_arr(DArray* darr, size_t k){
    if(k >= darr->size){
        printf("Error : index out of range\n");
        return -1;
    }
    return darr->arr[k];
}

void insert_at_arr(DArray* darr, size_t k, int val){
    if(k > darr->size){
        printf("Error : index out of range");
        return;
    }else if(k == darr->size){
        addlast_arr(darr, val);
        return;
    }
    if(darr->size == darr->capacity){
        resize_array(darr);
    }
    int tmp = val;
    int tmp2 = 0;
    darr->size++;
    for(size_t i = k; i < darr->size; ++i){
        tmp2 = get_at_arr(darr, i);
        set_at_arr(darr, i, tmp);
        tmp = tmp2;
    }
}

void remove_at_arr(DArray* darr, size_t k){
    if(k > darr->size){
        printf("Error : index k=%lld is out of array\n", k);
        return;
    }
    for(size_t i = k; i < darr->size-1; ++i){
        darr->arr[i] = darr->arr[i+1];
    }
    darr->size--;
}

size_t get_arr_capacity(DArray* darr){
    return darr->capacity;
}

size_t get_arr_size(DArray* darr){
    return darr->size;
}

int is_empty_arr(DArray* darr){
    return darr->size == 0;
}

void clear(DArray* darr){
    darr->size = 0;
}

int* get_data_arr(DArray* darr){
    return darr->arr;
}

void reserve(DArray* darr, size_t n){
    if(n < darr->size){
        printf("Warning : new size is smaller than previous array, values will be lost\n");
    }
    int* tmp = (int*)malloc(sizeof(int) * n);
    if(tmp == NULL){
        printf("Error : memory allocation of new array failed, operation aborted\n");
        return;
    }
    for(size_t i = 0; i < n; ++i){
        tmp[i] = darr->arr[i];
    }
    free(darr->arr);
    darr->capacity = n;
    darr->arr = tmp;
}

void shrink_to_fit_arr(DArray* darr){
    if(darr->size == 0){
        free(darr->arr);
        darr->arr = NULL;
        darr->capacity = 0;
    }
    int* tmp = (int*)malloc(sizeof(int) * darr->size);
    if(tmp == NULL){
        printf("Error : memory allocation of new array failed, operation aborted\n");
        return;
    }
    for(size_t i = 0; i < darr->size; ++i){
        tmp[i] = darr->arr[i];
    }
    free(darr->arr);
    darr->capacity = darr->size;
    darr->arr = tmp;
}

void free_arr(DArray* darr){
    free(darr->arr);
    free(darr);
}

void print_arr(DArray* darr){
    if(darr->size == 0){
        printf("{}");
        return;
    }
    printf("{");
    for(size_t i = 0; i < darr->size-1; ++i){
        printf("%d, ", darr->arr[i]);
    }
    printf("%d", darr->arr[darr->size-1]);
    printf("}\n");
}

int is_similar(DArray* darr1, DArray* darr2){
    if(darr1 == darr2){
        return 1;
    }
    if(darr1->size != darr2->size){
        return 0;
    }
    for(size_t i = 0; i < darr1->size; ++i){
        if(darr1->arr[i] != darr2->arr[i]){
            return 0;
        }
    }
    return 1;
}
