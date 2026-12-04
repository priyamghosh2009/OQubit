#include <qubit.h>
Qubit *zero(void){
    Qubit *q=malloc(sizeof(Qubit));
    if (!q) return NULL;
    q->alpha = 1.0;
    q->beta = 0.0;
    return q;
}
Qubit *one(void){
    Qubit *q=malloc(sizeof(Qubit));
     if (!q) return NULL;
    q->alpha = 0.0;
    q->beta = 1.0;
    return q;
}
Qubit *plus(void){
    Qubit *q=malloc(sizeof(Qubit));
    if(!q) return NULL;
    q->alpha=(1/sqrt(2));
    q->beta=(1/sqrt(2));
    return q;
}
Qubit *minus(void){
    Qubit *q=malloc(sizeof(Qubit));
    if (!q) return NULL;
    q->alpha=(1/sqrt(2));
    q->beta=-(1/sqrt(2));
    return q;
}
Qubit *plus_i(void){
    Qubit *q=malloc(sizeof(Qubit));
    if (!q) return NULL;
    q->alpha=(1/sqrt(2));
    q->beta=(I/sqrt(2));
    return q;
}
Qubit *minus_i(void){
    Qubit *q=malloc(sizeof(Qubit));
    if (!q) return NULL;
    q->alpha=(1/sqrt(2));
    q->beta=-(I/sqrt(2));
    return q;
}
double qubit_alpha_real(const Qubit *q){
 return creal(q->alpha);
}
double qubit_alpha_imag(const Qubit *q){
    return cimag(q->alpha);
}
double qubit_beta_real(const Qubit *q){
    return creal(q->beta);
}
double qubit_beta_imag(const Qubit *q){
    return cimag(q->beta);
}
bool qubit_normalize(Qubit *q) {
    if (!q) return false;
    double norm = hypot(cabs(q->alpha), cabs(q->beta));
    if (norm == 0.0 || !isfinite(norm))
    return false;
    q->alpha /= norm;
    q->beta /= norm;
    return true;
}
bool qubit_is_normalized(const Qubit *q) {
    if (!q) return false;
    double norm = hypot(cabs(q->alpha), cabs(q->beta));
    return isfinite(norm) && fabs(norm - 1.0) < 1e-9;
}
void qubit_free(Qubit *q) {
    free(q);
}
Matrix *qubit_to_matrix(Qubit *q){
if(!q) return NULL;
Matrix *m=matrix_create(2,1);
if(!m) return NULL;
matrix_set(m,0,0,q->alpha);
matrix_set(m,1,0,q->beta);
return m;
matrix_free(m);
}
Qubit *matrix_to_qubit(Matrix *m){
if(!m) return NULL;
Qubit *q=malloc(sizeof(Qubit));
if(!q) return NULL;
q->alpha=matrix_get(m,0,0);
q->beta=matrix_get(m,1,0);
return q;
free(q);
}