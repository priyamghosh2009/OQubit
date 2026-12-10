#include<matrix.h>
#include<stdio.h>
#include<stdint.h>
void matrix_free(Matrix *m) {
    if (!m)
        return;
    free(m->d);
    free(m);
}
Matrix *matrix_create(size_t rows, size_t cols) {
    if (rows == 0 || cols == 0) return NULL;
    if (rows > SIZE_MAX / cols) return NULL;
    size_t count = rows * cols;
    if (count > SIZE_MAX / sizeof(double complex)) return NULL;
    Matrix *m = malloc(sizeof(Matrix));
    if (!m) return NULL;
    m->d = calloc(count, sizeof(double complex));
    if (!m->d) {
        free(m);
        return NULL;
    }
    m->rows = rows;
    m->cols = cols;
    return m;
}
bool matrix_set(Matrix *m, size_t rows, size_t cols, double complex value) {
    if (!m || !m->d || rows >= m->rows || cols >= m->cols) {
        fprintf(stderr, "ERROR: Matrix index out of bounds\n");
        return false;
    }
    m->d[rows * m->cols + cols] = value;
    return true;
}
double complex matrix_get(Matrix *m, size_t rows, size_t cols) {
    if (!m || !m->d || rows >= m->rows || cols >= m->cols) {
        fprintf(stderr, "ERROR: Matrix index out of bounds\n");
        return 0.0 + 0.0 * I;
    }
    return m->d[rows * m->cols + cols];
}
Matrix *matrix_add(Matrix *a, Matrix *b) {
    if (!a || !b) return NULL;
    if (a->rows != b->rows || a->cols != b->cols) return NULL;
    Matrix *result = matrix_create(a->rows, a->cols);
    if (!result) return NULL;
    for (size_t i = 0; i < a->rows; i++) {
        for (size_t j = 0; j < a->cols; j++) {
            result->d[i * result->cols + j] =
                a->d[i * a->cols + j] +
                b->d[i * b->cols + j];
        }
    }
    return result;
}
Matrix *matrix_multiply(Matrix *a,Matrix *b){
    if (a == NULL || b == NULL) {
        fprintf(stderr, "Invalid Matrix\n");
        return NULL;
    }
    if (a->cols != b->rows) {
        fprintf(stderr, "Incompatible Matrix Dimensions\n");
        return NULL;
    }
    Matrix *result = matrix_create(a->rows, b->cols);
    if (result == NULL) {
        fprintf(stderr, "Memory Allocation Failed\n");
        return NULL;
    }
    for (size_t i = 0; i < a->rows; i++) {
        for (size_t j = 0; j < b->cols; j++) {
            double complex sum = 0.0;
            for (size_t k = 0; k < a->cols; k++) {
                sum += a->d[i * a->cols + k] * b->d[k * b->cols + j];
            }
            result->d[i * result->cols + j] = sum;
        }
    }
    return result;
}
Matrix *matrix_scalar_multiply(Matrix *a, Matrix *b){
    Matrix *bcc=matrix_create(a->rows,a->cols);
    if(a->rows!=b->rows || a->cols!=b->cols){
fprintf(stderr, "Non-Matching Matrix\n");
   return NULL;
}
    for (size_t i=0; i< a->rows; i++){
        for (size_t j=0;j< a->cols; j++){
            bcc->d[i * bcc->cols + j]=a->d[i*a->cols +j] * b->d[i*b->cols +j];
        }
    }
    return bcc;
}
Matrix *matrix_scalar_multiply_int(Matrix *a,int b){
    Matrix *bcc=matrix_create(a->rows,a->cols);
    for (size_t i=0; i< a->rows; i++){
        for (size_t j=0;j< a->cols; j++){
            bcc->d[i * bcc->cols + j]=a->d[i*a->cols +j] * b;
        }
    }
    return bcc;
}
Matrix *matrix_kronecker_product(Matrix *a, Matrix *b){
    if(!a||!b) return NULL;
    if(a->rows > SIZE_MAX / b->rows ||a->cols > SIZE_MAX / b->cols) return NULL;
    Matrix *result = matrix_create(a->rows * b->rows,a->cols * b->cols);
    if (!result) return NULL;
        for (size_t i = 0; i < a->rows; i++) {
        for (size_t j = 0; j < a->cols; j++) {
            for (size_t k = 0; k < b->rows; k++) {
                for (size_t l = 0; l < b->cols; l++) {
                    size_t row = i * b->rows + k;
                    size_t col = j * b->cols + l;
                    result->d[row * result->cols + col] =a->d[i * a->cols + j] * b->d[k * b->cols + l];
                }
            }
        }
    }
    return result;
}
void matrix_print(Matrix *m){
  if (m == NULL) {
        fprintf(stderr, "Invalid Matrix\n");
        return;
    }
    for (size_t i = 0; i < m->rows; i++) {
        for (size_t j = 0; j < m->cols; j++) {
            printf("%12.6f + %lfI",creal(m->d[i * m->cols + j]),cimag(m->d[i * m->cols + j]));
        }
        printf("\n");
    }
}