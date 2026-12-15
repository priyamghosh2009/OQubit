#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <oqubit.h>
#include <algorithm.h>
static StateVector *bell_state(void){
    Qubit q0 = {.alpha = 1.0, .beta = 0.0};
    Qubit q1 = {.alpha = 1.0, .beta = 0.0};
    StateVector *sv = statevector_create(&q0, &q1);
    if (!sv) return NULL;
    StateVector *step1 = apply_multi_gates(H, sv, QUBITS_NONE, QUBITS(0));
    if (!step1) goto fail;
    statevector_free(sv);
    sv = step1;
    StateVector *step2 = apply_multi_gates(CNOT, sv, QUBITS(0), QUBITS(1));
    if (!step2) goto fail;
    statevector_free(sv);
    sv = step2;
    return sv;
fail:
    statevector_free(sv);
    return NULL;
}
static StateVector *deutsch_algorithm(void){
    Qubit q0 = {.alpha = 1.0, .beta = 0.0};
    Qubit q1 = {.alpha = 0.0, .beta = 1.0};
    StateVector *sv = statevector_create(&q0, &q1);
    if (!sv) return NULL;
    StateVector *step1 = apply_multi_gates(H, sv, QUBITS_NONE, QUBITS(0));
    if (!step1) goto fail;
    statevector_free(sv);
    sv = step1;
    StateVector *step2 = apply_multi_gates(H, sv, QUBITS_NONE, QUBITS(1));
    if (!step2) goto fail;
    statevector_free(sv);
    sv = step2;
    StateVector *step3 = apply_multi_gates(H, sv, QUBITS_NONE, QUBITS(0));
    if (!step3) goto fail;
    statevector_free(sv);
    sv = step3;
    return sv;
fail:
    statevector_free(sv);
    return NULL;
}
static StateVector *bernstein_vazirani(void){
    Qubit q0 = {.alpha = 1.0, .beta = 0.0};
    Qubit q1 = {.alpha = 0.0, .beta = 1.0};
    StateVector *sv = statevector_create(&q0, &q1);
    if (!sv) return NULL;
    StateVector *step1 = apply_multi_gates(H, sv, QUBITS_NONE, QUBITS(0));
    if (!step1) goto fail;
    statevector_free(sv);
    sv = step1;
    StateVector *step2 = apply_multi_gates(X, sv, QUBITS_NONE, QUBITS(1));
    if (!step2) goto fail;
    statevector_free(sv);
    sv = step2;
    StateVector *step3 = apply_multi_gates(H, sv, QUBITS_NONE, QUBITS(1));
    if (!step3) goto fail;
    statevector_free(sv);
    sv = step3;
    StateVector *step4 = apply_multi_gates(CNOT, sv, QUBITS(0), QUBITS(1));
    if (!step4) goto fail;
    statevector_free(sv);
    sv = step4;
    StateVector *step5 = apply_multi_gates(H, sv, QUBITS_NONE, QUBITS(0));
    if (!step5) goto fail;
    statevector_free(sv);
    sv = step5;
    return sv;
fail:
    statevector_free(sv);
    return NULL;
}
static StateVector *deutsch_jozsa(void){
    Qubit q0 = {.alpha = 1.0, .beta = 0.0};
    Qubit q1 = {.alpha = 0.0, .beta = 1.0};
    StateVector *sv = statevector_create(&q0, &q1);
    if (!sv) return NULL;
    StateVector *step1 = apply_multi_gates(H, sv, QUBITS_NONE, QUBITS(0));
    if (!step1) goto fail;
    statevector_free(sv);
    sv = step1;
    StateVector *step2 = apply_multi_gates(X, sv, QUBITS_NONE, QUBITS(1));
    if (!step2) goto fail;
    statevector_free(sv);
    sv = step2;
    StateVector *step3 = apply_multi_gates(H, sv, QUBITS_NONE, QUBITS(1));
    if (!step3) goto fail;
    statevector_free(sv);
    sv = step3;
    StateVector *step4 = apply_multi_gates(CNOT, sv, QUBITS(0), QUBITS(1));
    if (!step4) goto fail;
    statevector_free(sv);
    sv = step4;
    StateVector *step5 = apply_multi_gates(H, sv, QUBITS_NONE, QUBITS(0));
    if (!step5) goto fail;
    statevector_free(sv);
    sv = step5;
    return sv;
fail:
    statevector_free(sv);
    return NULL;
}
StateVector *apply_algorithm(ALGORITHM_TYPE algo, ...){
    if (!gates_init()){
        fprintf(stderr, "OQubit: Gate initialization failed.\n");
        return NULL;
    }
    if (!H || !X || !CNOT){
        fprintf(stderr, "OQubit: Required gates are unavailable.\n");
        return NULL;
    }
    switch (algo){
        case ALGORITHM_BELL_STATE:
            return bell_state();
        case ALGORITHM_DEUTSCH:
            return deutsch_algorithm();
        case ALGORITHM_BERNSTEIN_VAZIRANI:
            return bernstein_vazirani();
        case ALGORITHM_DEUTSCH_JOZSA:
            return deutsch_jozsa();
        default:
            fprintf(stderr, "OQubit: Invalid algorithm.\n");
            return NULL;
    }
}