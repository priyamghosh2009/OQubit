#include<probabilities.h>
#include<complex.h>
#include<string.h>
double prob_q0(Qubit *q){
    if (!q) return -1.0;
    if (!qubit_is_normalized(q)){
        fprintf(stderr,"\nQUBIT NOT NORMALIZED!!!!!\n");
        return -900;
    }else return creal(q->alpha * conj(q->alpha));
}
double prob_q1(Qubit *q){
    if (!q) return -1.0;
      if (!qubit_is_normalized(q)){
        fprintf(stderr,"\nQUBIT NOT NORMALIZED!!!!!\n");
        return -900;
    }else 
    return creal(q->beta * conj(q->beta));
}
double prob_sv(const char *basis_state, StateVector *sv){
    if (!basis_state || !sv || !sv->state) return -1.0;
    if (strlen(basis_state) != sv->num_qubits) return -1.0;
    size_t index = 0;
    for (size_t i = 0; i < sv->num_qubits; i++){
        if (basis_state[i] != '0' && basis_state[i] != '1') return -1.0;
        index = (index << 1) | (size_t)(basis_state[i] - '0');
    }
    double complex amplitude = matrix_get(sv->state, index, 0);
    return creal(amplitude * conj(amplitude));
}