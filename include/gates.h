#ifndef OQUBIT_GATES_H
#define OQUBIT_GATES_H
#ifdef __cplusplus
extern "C" {
#endif
#include<stdlib.h>
#include<stdbool.h>
#include<complex.h>
#include<matrix.h>
#include<qubit.h>
#include<statevector.h>
typedef struct {
    const char *name;
    size_t num_controls;
    size_t num_targets;
    Matrix *m;
} Gate;
typedef struct {
    size_t count;
    const size_t *indices;
} QubitIndices;
#define QUBITS(...) \
    ((QubitIndices){ \
        sizeof((size_t[]){__VA_ARGS__}) / sizeof(size_t), \
        (size_t[]){__VA_ARGS__} \
    })
#define QUBITS_NONE ((QubitIndices){0, NULL})
extern Gate *ID;
extern Gate *H;
extern Gate *X;
extern Gate *Y;
extern Gate *Z;

extern Gate *CNOT;
extern Gate *CY;
extern Gate *CZ;
extern Gate *CH;

extern Gate *SWAP;
extern Gate *TOFFOLI;
extern Gate *CSWAP;
bool gates_init(void);
void gates_free(void);
Qubit *apply_single_gate(Gate *gate, Qubit *qubit);
StateVector *apply_multi_gates(Gate *gate,StateVector *sv,QubitIndices controls,QubitIndices targets);
#ifdef __cplusplus
}
#endif
#endif