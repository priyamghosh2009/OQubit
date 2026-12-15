#include<oqubit.h>
#include<time.h>
int main(void){
    /* Use of srand for Randomness of values */
    srand((unsigned int)time(NULL));
    /* calculate the measurement of a Qubit's value: */
    Qubit *q=plus();
    if (q == NULL)
        return 1;
    int result = measure_qubit(q);
    printf("Measurement result: %d\n", result);
    qubit_free(q);
    /* Statevector Measure just one qubit */
    gates_init();
    Qubit q0 = {.alpha = 1.0, .beta = 0.0};
    Qubit q1 = {.alpha = 1.0, .beta = 0.0};
    StateVector *sv = statevector_create(&q0, &q1);
    StateVector *step1 = apply_multi_gates(H, sv, QUBITS_NONE, QUBITS(0));
    statevector_free(sv);
    sv = step1;
    int result2 = measure_statevector(sv, 0);
    printf("Qubit 0 measurement: %d\n", result2);
    statevector_print(sv);
    /* Statevector measure all the Qubit's Measurement */
  int results[2];
if (measure_all(sv, results, 2)) {
    printf("Result: %d%d\n", results[0], results[1]);
}
statevector_free(sv);
gates_free();
return 0;
}