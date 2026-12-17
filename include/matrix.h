#ifndef OQUBIT_MATRIX_H
#define OQUBIT_MATRIX_H
#include<stdlib.h>
#include<complex.h>
#include<stdbool.h>
#include<oq_complex.h>
#ifdef __cplusplus
extern "C"{
#endif
typedef struct{
size_t rows;
size_t cols;
oq_complex *d;
} Matrix;
Matrix *matrix_create(size_t rows,size_t cols);
bool matrix_set(Matrix *m,size_t rows,size_t cols,oq_complex value);
oq_complex matrix_get(Matrix *m,size_t rows,size_t cols);
Matrix *matrix_add(Matrix *a,Matrix *b);
Matrix *matrix_multiply(Matrix *a,Matrix *b);
Matrix *matrix_scalar_multiply_int(Matrix *a,int b);
Matrix *matrix_kronecker_product(Matrix *a, Matrix *b);
Matrix *matrix_scalar_multiply(Matrix *a, Matrix *b);
void matrix_print(Matrix *m);
void matrix_free(Matrix *m);
#ifdef __cplusplus
}
#endif
#endif