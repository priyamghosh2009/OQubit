#include<statevector.h>
#include<stdlib.h>
#include<stdarg.h>
#include<qubit.h>
StateVector *statevector_create_n(size_t n, ...){
    if (n == 0 || n >= sizeof(size_t) * 8) return NULL;
    StateVector *sv = malloc(sizeof(StateVector));
    if (!sv) return NULL;
    sv->num_qubits = n;
    sv->dimension = (size_t)1 << n;
    sv->state = matrix_create(sv->dimension, 1);
    if (!sv->state) {
        free(sv);
        return NULL;
    }
    va_list args;
    va_start(args, n);
    Matrix *combined = NULL;
    for (size_t i = 0; i < n; i++) {
        Qubit *q = va_arg(args, Qubit *);
        if (!q) {
            va_end(args);
            matrix_free(combined);
            statevector_free(sv);
            return NULL;
        }
        if(!qubit_is_normalized(q)){
            fprintf(stderr,"\n ERROR PLEASE NORMALIZE THE QUBIT FOR PERFORMING OPERATIONS \n");
             return NULL;
            }
        Matrix *qm = qubit_to_matrix(q);
        if (!qm) {
            va_end(args);
            matrix_free(combined);
            statevector_free(sv);
            return NULL;
        }
        if (!combined) {
            combined = qm;
        } else {
            Matrix *next = matrix_kronecker_product(combined, qm);
            matrix_free(combined);
            matrix_free(qm);
            if (!next) {
                va_end(args);
                statevector_free(sv);
                return NULL;
            }
            combined = next;
        }
    }
    va_end(args);
    for (size_t i = 0; i < sv->dimension; i++) matrix_set(sv->state, i, 0, matrix_get(combined, i, 0));
    matrix_free(combined);
    return sv;
}
void statevector_free(StateVector *sv){
    if (!sv)return;
    matrix_free(sv->state);
    free(sv);
}
void statevector_print(StateVector *sv){
    if (!sv || !sv->state)return;
    printf("StateVector: %zu qubits\n", sv->num_qubits);
    printf("Dimension: %zu\n", sv->dimension);
    matrix_print(sv->state);
}