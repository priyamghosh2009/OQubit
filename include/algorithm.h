#ifndef OQUBIT_ALGORITHMS_H
#define OQUBIT_ALGORITHMS_H
#include <stdbool.h>
#include<statevector.h>
#ifdef __cplusplus
extern "C"{
#endif
typedef enum {
    ALGORITHM_BELL_STATE,
    ALGORITHM_DEUTSCH,
    ALGORITHM_BERNSTEIN_VAZIRANI,
    ALGORITHM_DEUTSCH_JOZSA,
} ALGORITHM_TYPE; 
StateVector *apply_algorithm(ALGORITHM_TYPE algo, ...);
#ifdef __cplusplus
}
#endif
#endif