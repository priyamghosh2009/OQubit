#include <stdio.h>
#include <oqubit.h>
int main(void){
    // Basic Gates in Quantum Computing
    if (!gates_init()) {
        printf("Gate initialization failed\n");
        return 1;
    }
    matrix_print(H->m);
    matrix_print(CNOT->m);
    // 
    Qubit q0 = {.alpha = 1.0, .beta = 0.0};
    Qubit q1 = {.alpha = 1.0, .beta = 0.0};
    StateVector *sv = statevector_create(&q0, &q1);
    statevector_print(sv);
    StateVector *step1 =apply_multi_gates(H, sv, QUBITS_NONE, QUBITS(0));
    statevector_print(step1);
    statevector_free(step1);
    statevector_free(sv);
    //
    Qubit qb={.alpha = 1.0, .beta = 0.0};
    Qubit *qa=apply_single_gate(H,&qb);
    printf("\n%lf + %lf I\n",qubit_alpha_real(qa),qubit_alpha_imag(qa));
    printf("\n%lf + %lf I\n",qubit_beta_real(qa),qubit_beta_imag(qa));
    qubit_free(qa);
    gates_free();
    return 0;
}