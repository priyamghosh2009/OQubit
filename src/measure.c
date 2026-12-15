#include <measure.h>
#include <math.h>
#include <stdlib.h>
#include <stdint.h>
#include <limits.h>
#include <complex.h>
static double measurement_random(void) {
    return (double)rand() / ((double)RAND_MAX + 1.0);
}
static bool qubit_probabilities(const Qubit *q,double *p0,double *p1,double *total){
    if (q == NULL || p0 == NULL || p1 == NULL || total == NULL) return false;
    double complex alpha = q->alpha;
    double complex beta = q->beta;
    if (!isfinite(creal(alpha)) ||!isfinite(cimag(alpha)) ||!isfinite(creal(beta)) ||!isfinite(cimag(beta))) return false;
    *p0 = creal(alpha * conj(alpha));
    *p1 = creal(beta * conj(beta));
    *total = *p0 + *p1;
    return isfinite(*p0) &&isfinite(*p1) &&isfinite(*total) &&*total > 0.0;
}
static bool statevector_valid(const StateVector *sv) {
    if (sv == NULL || sv->state == NULL) return false;
    if (sv->num_qubits >= sizeof(size_t) * CHAR_BIT) return false;
    size_t expected = (size_t)1 << sv->num_qubits;
    if (sv->dimension != expected || sv->state->d == NULL) return false;
    bool valid_shape =(sv->state->rows == expected && sv->state->cols == 1) ||(sv->state->rows == 1 && sv->state->cols == expected);
    if (!valid_shape) return false;
    for (size_t i = 0; i < expected; i++) {
        double complex amplitude = sv->state->d[i];
        if (!isfinite(creal(amplitude)) || !isfinite(cimag(amplitude))) return false;
    }
    return true;
}
static bool statevector_probabilities(const StateVector *sv,size_t qubit,double *p0,double *p1){
    if (!statevector_valid(sv) || qubit >= sv->num_qubits || p0 == NULL ||p1 == NULL) return false;
    *p0 = 0.0;
    *p1 = 0.0;
    size_t bit = (size_t)1 << (sv->num_qubits - 1 - qubit);
    for (size_t i = 0; i < sv->dimension; i++) {
        double complex amplitude = sv->state->d[i];
        double probability = creal(amplitude * conj(amplitude));
        if (!isfinite(probability))
            return false;
        if ((i & bit) == 0)
            *p0 += probability;
        else
            *p1 += probability;
    }
    double total = *p0 + *p1;
    return isfinite(*p0) && isfinite(*p1) && isfinite(total) && total > 0.0;
}
int measure_qubit(Qubit *q) {
    double p0, p1, total;
    if (!qubit_probabilities(q, &p0, &p1, &total)) return -1;
    int result = measurement_random() < (p0 / total) ? 0 : 1;
    if (result == 0) {
        q->alpha = 1.0 + 0.0 * I;
        q->beta = 0.0 + 0.0 * I;
    } else {
        q->alpha = 0.0 + 0.0 * I;
        q->beta = 1.0 + 0.0 * I;
    }
    return result;
}
int measure_statevector(StateVector *sv, size_t qubit) {
    double p0, p1;
    if (!statevector_probabilities(sv, qubit, &p0, &p1)) return -1;
    double total = p0 + p1;
    int result = measurement_random() < (p0 / total) ? 0 : 1;
    double selected_probability = result == 0 ? p0 : p1;
    if (selected_probability <= 0.0) return -1;
    size_t bit = (size_t)1 << (sv->num_qubits - 1 - qubit);
    double scale = sqrt(total / selected_probability);
    if (!isfinite(scale)) return -1;
    for (size_t i = 0; i < sv->dimension; i++) {
        bool matches = ((i & bit) != 0) == (result == 1);
        if (!matches) {
            sv->state->d[i] = 0.0 + 0.0 * I;
        } else {
            sv->state->d[i] *= scale;
        }
    }
    return result;
}
bool measure_all(StateVector *sv, int *results, size_t count) {
    if (!statevector_valid(sv) || results == NULL) return false;
    if (count != sv->num_qubits) return false;
    for (size_t i = 0; i < count; i++) {
        double p0, p1;
        if (!statevector_probabilities(sv, i, &p0, &p1)) return false;
    }
    for (size_t i = 0; i < count; i++) {
        int result = measure_statevector(sv, i);
        if (result == -1) return false;
        results[i] = result;
    }
    return true;
}