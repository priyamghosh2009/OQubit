#include<statevector.h>
#include<stdlib.h>
#include<stdarg.h>
#include<qubit.h>
static StateVector *statevector_create_from_array(size_t n,Qubit **qubits){
    if (n == 0 || n >= sizeof(size_t) * 8 || !qubits) return NULL;
    StateVector *sv = malloc(sizeof(StateVector));
    if (!sv) return NULL;
    sv->num_qubits = n;
    sv->dimension = (size_t)1 << n;
    sv->state = matrix_create(sv->dimension, 1);
    if (!sv->state) {
        free(sv);
        return NULL;
    }
    Matrix *combined = NULL;
    for (size_t i = 0; i < n; i++) {
        Qubit *q = qubits[i];
        if (!q || !qubit_is_normalized(q))
            goto fail;
        Matrix *qm = qubit_to_matrix(q);
        if (!qm)
            goto fail;
        if (!combined) {
            combined = qm;
        } else {
            Matrix *next = matrix_kronecker_product(combined, qm);
            matrix_free(combined);
            matrix_free(qm);
            if (!next)
                goto fail;
            combined = next;
        }
    }
    for (size_t i = 0; i < sv->dimension; i++) {
        if (!matrix_set(sv->state,i,0,matrix_get(combined, i, 0))) goto fail;
    }
    matrix_free(combined);
    return sv;
fail:
    matrix_free(combined);
    statevector_free(sv);
    return NULL;
}
StateVector *statevector_create_array(size_t n,Qubit **qubits){
    return statevector_create_from_array(n, qubits);
}
StateVector *statevector_create_n(size_t n, ...) {
    if (n == 0 || n >= sizeof(size_t) * 8) return NULL;
    Qubit **qubits = malloc(n * sizeof(Qubit *));
    if (!qubits) return NULL;
    va_list args;
    va_start(args, n);
    for (size_t i = 0; i < n; i++)
        qubits[i] = va_arg(args, Qubit *);
    va_end(args);
    StateVector *sv = statevector_create_from_array(n, qubits);
    free(qubits);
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