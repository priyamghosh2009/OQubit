#ifndef OQUBIT_QUBIT_H
#define OQUBIT_QUBIT_H
#include<complex.h>
#include<stdio.h>
#include<stdlib.h>
#include<math.h>
#include<stdbool.h>
#include<matrix.h>
#include<oq_complex.h>
#ifdef __cplusplus
extern "C"{
#endif
typedef struct {
    oq_complex alpha;
    oq_complex beta;
} Qubit;
Qubit *zero(void);
Qubit *one(void);
Qubit *plus(void);
Qubit *minus(void);
Qubit *plus_i(void);
Qubit *minus_i(void);
void qubit_free(Qubit *q);
double qubit_alpha_real(const Qubit *q);
double qubit_alpha_imag(const Qubit *q);
double qubit_beta_real(const Qubit *q);
double qubit_beta_imag(const Qubit *q);
bool qubit_normalize(Qubit *q);
bool qubit_is_normalized(const Qubit *q);
Matrix *qubit_to_matrix(Qubit *qubit);
Qubit *matrix_to_qubit(Matrix *matrix);
#ifdef __cplusplus
}
#endif
#endif 