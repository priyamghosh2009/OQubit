#include<oqubit.h>
int main(void){
    Qubit *q1=minus_i();
    Qubit *q2 =minus();
    Qubit *q3=plus_i();
    StateVector *sv = statevector_create(q1,q2);
    if (!sv) {
        printf("StateVector creation failed!\n");
        return 1;
    }
    StateVector *sv2 = statevector_create(q1,q2,q3);
    if (!sv2) {
        printf("StateVector creation failed!\n");
        return 1;
    }
    statevector_print(sv);
    statevector_print(sv2);
    statevector_free(sv);
    statevector_free(sv2);
    return 0;
}