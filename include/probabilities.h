#ifndef OQUBIT_PROBS_H
#define OQUBIT_PROBS_H
#include<qubit.h>
#include<statevector.h>
#ifdef __cplusplus
extern "C"{
#endif
double prob_q0(Qubit *q);
double prob_q1(Qubit *q);
double prob_sv(const char *basis_state, StateVector *sv);
#ifdef __cplusplus
}
#endif
#endif