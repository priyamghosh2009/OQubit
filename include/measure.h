#ifndef OQUBIT_MEASURE_H
#define OQUBIT_MEASURE_H
#include <stdbool.h>
#include <stddef.h>
#include <qubit.h>
#include <statevector.h>
#ifdef __cplusplus
extern "C" {
#endif
int measure_qubit(Qubit *q);
int measure_statevector(StateVector *sv, size_t qubit);
bool measure_all(StateVector *sv, int *results, size_t count);
#ifdef __cplusplus
}
#endif
#endif