#ifndef OQUBIT_COMPLEX_H
#define OQUBIT_COMPLEX_H
#ifdef __cplusplus
typedef __complex__ double oq_complex;
#else
#include <complex.h>
typedef double complex oq_complex;
#endif
#endif