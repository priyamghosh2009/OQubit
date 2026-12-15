#include<oqubit.h>
int main(void){
    /*
    TOTAL TYPES OF ALGORITHMS PRESENT IN OQUBIT 0.3.0 are:
    ALGORITHM_BELL_STATE,
    ALGORITHM_DEUTSCH,
    ALGORITHM_BERNSTEIN_VAZIRANI,
    ALGORITHM_DEUTSCH_JOZSA,

    these are of enum type 

    apply_algorithm(AlgorithmType enum) returns a StateVector data Type 
    */
    StateVector *sv=apply_algorithm(ALGORITHM_DEUTSCH);
    statevector_print(sv);
    statevector_free(sv);
    StateVector *sv1=apply_algorithm(ALGORITHM_BELL_STATE);
    statevector_print(sv1);
    statevector_free(sv1);
    StateVector *sv2=apply_algorithm(ALGORITHM_DEUTSCH_JOZSA);
    statevector_print(sv2);
    statevector_free(sv2);
    StateVector *sv3=apply_algorithm(ALGORITHM_BERNSTEIN_VAZIRANI);
    statevector_print(sv3);
    statevector_free(sv3);
    return 0;
}