#include<matrix.h>
#include<stdio.h>
#include<stdint.h>
void matrix_free(Matrix *m){
    free(m->d);
    free(m);
}
Matrix *matrix_create(size_t rows,size_t cols){
    Matrix *m=malloc(sizeof(Matrix));
    m->rows=rows;
    m->cols=cols;
    m->d=malloc(rows*cols*sizeof(double complex));
    return m;
}
bool matrix_set(Matrix *m,int rows,int cols,complex value){
    m->d[rows * m->cols + cols] = value;
    return true;
}
double complex matrix_get(Matrix *m,size_t rows,size_t cols){
    if (cols>m->cols || rows >m->rows){
        fprintf(stderr,"ERROR OUT OF BOUNDS");
        return 0 + 0*I;
    }
    return (m->d[rows * m->cols + cols ]);
}
Matrix *matrix_add(Matrix *a,Matrix *b){
    if (a == NULL || b == NULL) {
        fprintf(stderr, "Invalid Matrix\n");
        return NULL;
    }
Matrix *bcc=matrix_create(a->rows,a->cols);
    if(a->rows!=b->rows || a->cols!=b->cols){
fprintf(stderr, "Non-Matching Matrix\n");
   return NULL;
}
for (size_t i=0; i< a->rows; i++){
        for (size_t j=0;j< a->cols; j++){
            bcc->d[i * bcc->cols + j]=a->d[i*a->cols +j] + b->d[i*b->cols + j];
        }
    }
return bcc;
matrix_free(bcc);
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
    matrix_free(bcc);
}
Matrix *matrix_scalar_multiply_int(Matrix *a,int b){
    Matrix *bcc=matrix_create(a->rows,a->cols);
    for (size_t i=0; i< a->rows; i++){
        for (size_t j=0;j< a->cols; j++){
            bcc->d[i * bcc->cols + j]=a->d[i*a->cols +j] * b;
        }
    }
    return bcc;
    matrix_free(bcc);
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
    matrix_free(result);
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