#include<oqubit.h>
int main(void){
    // Create a 2x2 Matrix named as m
    Matrix *m=matrix_create(2,2);
    matrix_set(m,0,0,2);
    matrix_set(m,0,1,9);
    matrix_set(m,1,0,10);
    matrix_set(m,1,1,20);
    printf("\n\n\n");
    matrix_print(m);

    // Create 2 2x2 Matrix and perform addition 
    Matrix *m1=matrix_create(2,2);
    matrix_set(m1,0,0,40);
    matrix_set(m1,0,1,19);
    matrix_set(m1,1,0,72);
    matrix_set(m1,1,1,89);
    printf("\n\n\n");
    matrix_print(m1);
    Matrix *m2=matrix_add(m,m1);
    printf("\n\n\n");
    matrix_print(m2);
    matrix_free(m2);

    // Create 1 2x2 Matrix and multiply the Matrix with 7
    Matrix *m3=matrix_create(2,2);
    matrix_set(m3,0,0,2);
    matrix_set(m3,0,1,9);
    matrix_set(m3,1,0,10);
    matrix_set(m3,1,1,20);
    printf("\n\n\n");
    matrix_print(m3);
    Matrix *m4=matrix_scalar_multiply_int(m3,7);
    printf("\n\n\n");
    matrix_print(m4);
    matrix_free(m4);

    // Perform an Element-Wise Multiplication on two 2x2 Matrix
    Matrix *m5=matrix_create(2,2);
    matrix_set(m5,0,0,40);
    matrix_set(m5,0,1,19);
    matrix_set(m5,1,0,72);
    matrix_set(m5,1,1,89);
    printf("\n\n\n");
    matrix_print(m5);

    Matrix *m6=matrix_create(2,2);
    matrix_set(m6,0,0,2);
    matrix_set(m6,0,1,9);
    matrix_set(m6,1,0,10);
    matrix_set(m6,1,1,20);
    printf("\n\n\n");
    matrix_print(m6);

    Matrix *m7=matrix_scalar_multiply(m5,m6);
    printf("\n\n\n");
    matrix_print(m7);
    matrix_free(m7);

    // Perform a Matrix-multiplication on two Matrix of order 2x2 and find out its result.
    Matrix *m8=matrix_create(2,2);
    matrix_set(m8,0,0,2);
    matrix_set(m8,0,1,9);
    matrix_set(m8,1,0,10);
    matrix_set(m8,1,1,20);
    printf("\n\n\n");
    matrix_print(m8);

    Matrix *m9=matrix_create(2,2);
    matrix_set(m9,0,0,40);
    matrix_set(m9,0,1,19);
    matrix_set(m9,1,0,72);
    matrix_set(m9,1,1,89);
    printf("\n\n\n");
    matrix_print(m9);

    Matrix *m10=matrix_multiply(m8,m9);
    printf("\n\n\n");
    matrix_print(m10);
    matrix_free(m10);

    //Perform a knocker Product of 2x2 matrix
    Matrix *m11=matrix_kronecker_product(m8,m9);
    printf("\n\n\n");
    matrix_print(m11);

    matrix_free(m);
    matrix_free(m1);
    matrix_free(m3);
    matrix_free(m5);
    matrix_free(m6);
    matrix_free(m8);
    matrix_free(m9);
    matrix_free(m11);
    
    return 0;
}