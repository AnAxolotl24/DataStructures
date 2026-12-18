#include "Matrix.h"

void matrix_initialization(Matrix* mat, size_t row, size_t column){
    if(mat == NULL){
        fprintf(stderr, "Error, couldn't initialize matrix, pointer to matrix is NULL\n");
        return;
    }
    mat->matrix = calloc(row*column, sizeof(*mat->matrix));
    if(mat->matrix == NULL){
        fprintf(stderr, "Error, couldn't initialize matrix pointer, memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    mat->row = row;
    mat->column = column;
}

Matrix* matrix_pointer_initialization(size_t row, size_t column){
    Matrix* res = (Matrix*)malloc(sizeof(*res));
    if(res == NULL){
        fprintf(stderr, "Error, couldn't initialize matrix pointer, memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    res->matrix = (int*)malloc(sizeof(*res->matrix) * row * column);
    if(res->matrix == NULL){
        fprintf(stderr, "Error, couldn't initialize matrix pointer, memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    res->row = row;
    res->column = column;
    for(size_t i = 0; i < row * column; ++i){
        res->matrix[i] = 0;
    }
    return res;
}

void matrix_free(Matrix* mat){
    if(mat == NULL){
        fprintf(stderr, "Error, couldn't free matrix, pointer to matrix is NULL\n");
        return;
    }
    free(mat->matrix);
    mat->column = 0;
    mat->row = 0;
}

void matrix_pointer_free(Matrix* mat){
    if(mat == NULL){
        fprintf(stderr, "Error, couldn't free matrix, pointer to matrix is NULL\n");
        return;
    }
    free(mat->matrix);
    free(mat);
}

int matrix_get(Matrix* mat, size_t y, size_t x){
    if(mat == NULL){
        fprintf(stderr, "Error : couldn't get value, pointer to matrix is NULL\n");
        exit(EXIT_FAILURE);
    }
    if(y >= mat->row){
        fprintf(stderr, "Error : couldn't get value, row index out of range\n");
        exit(EXIT_FAILURE);
    }else if(x >= mat->column){
        fprintf(stderr, "Error : couldn't get value, Column index out of range\n");
        exit(EXIT_FAILURE);
    }
    return mat->matrix[x + y * mat->column];
}

void matrix_set(Matrix* mat, size_t y, size_t x, int val){
    if(mat == NULL){
        fprintf(stderr, "Error : couldn't set value, pointer to matrix is NULL\n");
        return;
    }
    if(y >= mat->row){
        fprintf(stderr, "Error : couldn't set value, row index out of range\n");
        return;
    }else if(x >= mat->column){
        fprintf(stderr, "Error : couldn't set value, column index out of range\n");
        return;
    }
    mat->matrix[x + y * mat->column] = val;
}

void matrix_display(Matrix* mat){
    if(mat == NULL){
        fprintf(stderr, "Error : couldn't display matrix, pointer to matrix is NULL\n");
        return;
    }
    for(size_t i = 0; i < (mat->row * mat->column); ++i){
        if(i%(mat->row) == 0){
            printf("\n");
        }
        printf("%d ", mat->matrix[i]);
    }
    printf("\n");
}

void matrix_clear(Matrix* mat){
    if(mat == NULL){
        fprintf(stderr, "Error : couldn't clear matrix, pointer to matrix is NULL\n");
        return;
    }
    for(size_t i = 0; i < (mat->row * mat->column); ++i){
        mat->matrix[i] = 0;
    }
}

Matrix* matrix_pointer_addition(Matrix* mat, Matrix* rix){
    if(mat == NULL || rix == NULL){
        fprintf(stderr, "Error : couldn't add matrix, one of the matrix pointer is NULL");
        return NULL;
    }else if((mat->row != rix->row) || (mat->column != rix->column)){
        fprintf(stderr, "Error : couldn't add matrix, matrix are not of the same size\n");
        return NULL;
    }
    Matrix* res = matrix_pointer_initialization(mat->row, mat->column);
    for(size_t i = 0; i < (mat->row * mat->column); ++i){
        res->matrix[i] = mat->matrix[i] + rix->matrix[i];
    }
    return res;
}

void matrix_addition(Matrix* mat, Matrix* rix, Matrix* res){
    if(mat == NULL || rix == NULL || res == NULL){
        fprintf(stderr, "Error : couldn't add matrix, one of the matrix pointer is NULL");
        return;
    }else if((mat->row != rix->row) || (mat->column != rix->column) || (res->column != rix->column) || (res->row != rix->row)){
        fprintf(stderr, "Error : couldn't add matrix, matrix are not of the same size\n");
        return;
    }
    for(size_t i = 0; i < (mat->row * mat->column); ++i){
        res->matrix[i] = mat->matrix[i] + rix->matrix[i];
    }
}

Matrix* matrix_pointer_substraction(Matrix* mat, Matrix* rix){
    if(mat == NULL || rix == NULL){
        fprintf(stderr, "Error : couldn't substract matrix, one of the matrix pointer is NULL");
        return NULL;
    }else if((mat->row != rix->row) || (mat->column != rix->column)){
        fprintf(stderr, "Error : couldn't substract matrix, matrix are not of the same size\n");
        return NULL;
    }
    Matrix* res = matrix_pointer_initialization(mat->row, mat->column);
    for(size_t i = 0; i < (mat->row * mat->column); ++i){
        res->matrix[i] = mat->matrix[i] - rix->matrix[i];
    }
    return res;
}

void matrix_substraction(Matrix* mat, Matrix* rix, Matrix* res){
    if(mat == NULL || rix == NULL || res == NULL){
        fprintf(stderr, "Error : couldn't substract matrix, one of the matrix pointer is NULL");
        return;
    }else if((mat->row != rix->row) || (mat->column != rix->column) || (res->column != rix->column) || (res->row != rix->row)){
        fprintf(stderr, "Error : couldn't substract matrix, matrix are not of the same size\n");
        return;
    }
    for(size_t i = 0; i < (mat->row * mat->column); ++i){
        res->matrix[i] = mat->matrix[i] - rix->matrix[i];
    }
}

Matrix* matrix_pointer_cubic_multiplication(Matrix* mat, Matrix* rix){
    if(mat == NULL || rix == NULL){
        fprintf(stderr, "Error : couldn't multiply, one of the matrix pointer is NULL");
        return NULL;
    }else if((mat->row != rix->row) || (mat->column != rix->column)){
        fprintf(stderr, "Error : cannot multiply, matrix are not of the same size\n");
        return NULL;
    }
    Matrix* res = matrix_pointer_initialization(mat->row, mat->column);
    for(size_t i = 0; i < mat->column; ++i){
        for(size_t j = 0 ; j < mat->row; ++j){
            for(size_t k = 0; k < mat->row; ++k){
                res->matrix[j + i * mat->column] += mat->matrix[k + i * mat->column] * rix->matrix[j + k * mat->column];
            }
        }
    }
    return res;
}

void matrix_cubic_multiplication(Matrix* mat, Matrix* rix, Matrix* res){
    if(mat == NULL || rix == NULL ||res == NULL){
        fprintf(stderr, "Error : couldn't multiply, one of the matrix pointer is NULL");
        return;
    }else if((mat->row != rix->row) || (mat->column != rix->column) || (res->column != rix->column) || (res->row != rix->row)){
        //Different size matrix multiplication to be added in the near future
        fprintf(stderr, "Error : cannot multiply, matrix are not of the same size\n");
        return;
    }
    for(size_t i = 0; i < mat->column; ++i){
        for(size_t j = 0 ; j < mat->row; ++j){
            for(size_t k = 0; k < mat->row; ++k){
                res->matrix[j + i * mat->column] += mat->matrix[k + i * mat->column] * rix->matrix[j + k * mat->column];
            }
        }
    }
}

void matrix_copy(Matrix* example, Matrix* copier){
    if(example == NULL || copier == NULL){
        fprintf(stderr, "Error : couldn't copy matrix, one of the matrix pointer is NULL\n");
        return;
    }else if(example->row != copier->row || example->column != copier->column){
        fprintf(stderr, "Error : couldn't copy, matrix are not of the same size\n");
        return;
    }
    for(size_t i = 0; i < example->row * example->column; ++i){
        copier->matrix[i] = example->matrix[i];
    }
}

int main(void){
    Matrix* test = matrix_pointer_initialization(3, 3);
    Matrix* A = matrix_pointer_initialization(3, 3);
    matrix_set(test, 0, 0, 1);
    matrix_set(test, 1, 1, 1);
    matrix_set(test, 2, 2, 1);
    matrix_set(A, 0, 1, 10);
    matrix_set(A, 1, 0, 10);
    matrix_copy(A, test);
    matrix_display(A);
    matrix_display(test);
    matrix_free(A);
    matrix_free(test);
    return 0;
}
