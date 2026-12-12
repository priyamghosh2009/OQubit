#ifndef OQUBIT_STATEVECTOR_H
#define OQUBIT_STATEVECTOR_H
#include<stddef.h>
#include<qubit.h>
#include<matrix.h>
#ifdef __cplusplus
extern "C"{
#endif
typedef struct{
    size_t num_qubits;
    size_t dimension;
    Matrix *state;
}StateVector;
StateVector *statevector_create_n(size_t n, ...);
StateVector *statevector_create_array(size_t n,Qubit **qubits);
void statevector_free(StateVector *sv);
void statevector_print(StateVector *sv);
#define statevector_create(...) \
    statevector_create_n( \
        sizeof((Qubit *[]){__VA_ARGS__}) / sizeof(Qubit *), \
        __VA_ARGS__ \
    )
#ifdef __cplusplus
}
#endif
#endif