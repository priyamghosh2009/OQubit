#include<oqubit.h>
int main(void){
Qubit *q0=minus_i(); 
Qubit *q1 = plus_i();
StateVector *sv = statevector_create(q0,q1);
printf("P(q0 = 0): %f\n", prob_q0(q0));
printf("P(q0 = 1): %f\n", prob_q1(q1));
printf("P(|00>): %f\n", prob_sv("00", sv));
printf("P(|01>): %f\n", prob_sv("01", sv));
printf("P(|10>): %f\n", prob_sv("10", sv));
printf("P(|11>): %f\n", prob_sv("11", sv));
return 0;
}