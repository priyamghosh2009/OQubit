#include<stdio.h>
#include<stdlib.h>
#include<stdint.h>
#include<math.h>
#include<complex.h>
#include<gates.h>
Gate *ID = NULL;
Gate *H = NULL;
Gate *X = NULL;
Gate *Y = NULL;
Gate *Z = NULL;
Gate *CNOT = NULL;
Gate *CY = NULL;
Gate *CZ = NULL;
Gate *CH = NULL;
Gate *SWAP = NULL;
Gate *TOFFOLI = NULL;
Gate *CSWAP = NULL;
static Gate *gate_create(const char *name,size_t controls,size_t targets){
    if (controls > SIZE_MAX - targets)return NULL;
    size_t qubits = controls + targets;
    if (qubits >= sizeof(size_t) * 8)return NULL;
    size_t dimension = (size_t)1 << qubits;
    Gate *g = malloc(sizeof(Gate));
    if (!g)return NULL;
    g->name = name;
    g->num_controls = controls;
    g->num_targets = targets;
    g->m = matrix_create(dimension, dimension);
    if (!g->m) {
        free(g);
        return NULL;
    }
    return g;
}
static void gate_destroy(Gate **g){
    if (!g || !*g)return;
    matrix_free((*g)->m);
    free(*g);
    *g = NULL;
}
static bool set(Gate *g,size_t row,size_t col,double complex value){
    return g && g->m && matrix_set(g->m, (int)row, (int)col, value);
}
bool gates_init(void){
    const double s = 1.0 / sqrt(2.0);
    ID = gate_create("ID", 0, 1);
    if (!ID) goto fail;
    if (!set(ID, 0, 0, 1)) goto fail;
    if (!set(ID, 1, 1, 1)) goto fail;
    H = gate_create("H", 0, 1);
    if (!H) goto fail;
    if (!set(H, 0, 0, s)) goto fail;
    if (!set(H, 0, 1, s)) goto fail;
    if (!set(H, 1, 0, s)) goto fail;
    if (!set(H, 1, 1, -s)) goto fail;
    X = gate_create("X", 0, 1);
    if (!X) goto fail;
    if (!set(X, 0, 1, 1)) goto fail;
    if (!set(X, 1, 0, 1)) goto fail;
    Y = gate_create("Y", 0, 1);
    if (!Y) goto fail;
    if (!set(Y, 0, 1, -I)) goto fail;
    if (!set(Y, 1, 0, I)) goto fail;
    Z = gate_create("Z", 0, 1);
    if (!Z) goto fail;
    if (!set(Z, 0, 0, 1)) goto fail;
    if (!set(Z, 1, 1, -1)) goto fail;
    CNOT = gate_create("CNOT", 1, 1);
    if (!CNOT) goto fail;
    if (!set(CNOT, 0, 0, 1)) goto fail;
    if (!set(CNOT, 1, 1, 1)) goto fail;
    if (!set(CNOT, 2, 3, 1)) goto fail;
    if (!set(CNOT, 3, 2, 1)) goto fail;
    CY = gate_create("CY", 1, 1);
    if (!CY) goto fail;
    if (!set(CY, 0, 0, 1)) goto fail;
    if (!set(CY, 1, 1, 1)) goto fail;
    if (!set(CY, 2, 3, -I)) goto fail;
    if (!set(CY, 3, 2, I)) goto fail;
    CZ = gate_create("CZ", 1, 1);
    if (!CZ) goto fail;
    if (!set(CZ, 0, 0, 1)) goto fail;
    if (!set(CZ, 1, 1, 1)) goto fail;
    if (!set(CZ, 2, 2, 1)) goto fail;
    if (!set(CZ, 3, 3, -1)) goto fail;
    CH = gate_create("CH", 1, 1);
    if (!CH) goto fail;
    if (!set(CH, 0, 0, 1)) goto fail;
    if (!set(CH, 1, 1, 1)) goto fail;
    if (!set(CH, 2, 2, s)) goto fail;
    if (!set(CH, 2, 3, s)) goto fail;
    if (!set(CH, 3, 2, s)) goto fail;
    if (!set(CH, 3, 3, -s)) goto fail;
    SWAP = gate_create("SWAP", 0, 2);
    if (!SWAP) goto fail;
    if (!set(SWAP, 0, 0, 1)) goto fail;
    if (!set(SWAP, 1, 2, 1)) goto fail;
    if (!set(SWAP, 2, 1, 1)) goto fail;
    if (!set(SWAP, 3, 3, 1)) goto fail;
    TOFFOLI = gate_create("TOFFOLI", 2, 1);
    if (!TOFFOLI) goto fail;
    for (size_t i = 0; i < 6; i++)
        if (!set(TOFFOLI, i, i, 1)) goto fail;
    if (!set(TOFFOLI, 6, 7, 1)) goto fail;
    if (!set(TOFFOLI, 7, 6, 1)) goto fail;
    CSWAP = gate_create("CSWAP", 1, 2);
    if (!CSWAP) goto fail;
    for (size_t i = 0; i < 5; i++)
        if (!set(CSWAP, i, i, 1)) goto fail;
    if (!set(CSWAP, 5, 6, 1)) goto fail;
    if (!set(CSWAP, 6, 5, 1)) goto fail;
    if (!set(CSWAP, 7, 7, 1)) goto fail;
    return true;
fail:
    gates_free();
    return false;
}
void gates_free(void){
    gate_destroy(&ID);
    gate_destroy(&H);
    gate_destroy(&X);
    gate_destroy(&Y);
    gate_destroy(&Z);
    gate_destroy(&CNOT);
    gate_destroy(&CY);
    gate_destroy(&CZ);
    gate_destroy(&CH);
    gate_destroy(&SWAP);
    gate_destroy(&TOFFOLI);
    gate_destroy(&CSWAP);
}
Qubit *apply_single_gate(Gate *gate, Qubit *qubit){
    if (!gate || !qubit || !gate->m)return NULL;
    if (gate->num_controls != 0 ||gate->num_targets != 1 ||gate->m->rows != 2 ||gate->m->cols != 2){
        fprintf(stderr,"Please use a Gate that operates on a Single Qubit.\n");
        return NULL;
    }
    Matrix *qmx = qubit_to_matrix(qubit);
    if (!qmx)return NULL;
    Matrix *result = matrix_multiply(gate->m, qmx);
    matrix_free(qmx);
    if (!result)return NULL;
    Qubit *out = matrix_to_qubit(result);
    matrix_free(result);
    return out;
}
static bool validate_indices(StateVector *sv,Gate *gate,QubitIndices controls,QubitIndices targets){
    if (!sv || !gate || !gate->m)return false;
    if (!sv->state)return false;
    if (controls.count != gate->num_controls ||targets.count != gate->num_targets)return false;
    if ((controls.count && !controls.indices) ||(targets.count && !targets.indices))return false;
    if (controls.count + targets.count > sv->num_qubits)return false;
    for (size_t i = 0; i < controls.count; i++) {
        if (controls.indices[i] >= sv->num_qubits)return false;
        for (size_t j = i + 1; j < controls.count; j++)
            if (controls.indices[i] == controls.indices[j])return false;
        for (size_t j = 0; j < targets.count; j++)
            if (controls.indices[i] == targets.indices[j])return false;
    }
    for (size_t i = 0; i < targets.count; i++) {
        if (targets.indices[i] >= sv->num_qubits)return false;
        for (size_t j = i + 1; j < targets.count; j++)
            if (targets.indices[i] == targets.indices[j])return false;
    }
    size_t total = controls.count + targets.count;
    if (total >= sizeof(size_t) * 8)return false;
    size_t dimension = (size_t)1 << total;
    if (gate->m->rows != dimension ||gate->m->cols != dimension)return false;
    if (sv->num_qubits >= sizeof(size_t) * 8)return false;
    if (sv->dimension != ((size_t)1 << sv->num_qubits))return false;
    if (sv->state->rows != sv->dimension ||sv->state->cols != 1)return false;
    return true;
}
StateVector *apply_multi_gates(Gate *gate,StateVector *sv,QubitIndices controls,QubitIndices targets){
    if (!validate_indices(sv, gate, controls, targets)) {
        fprintf(stderr,"Invalid gate, control indices, target indices, or StateVector.\n");
        return NULL;
    }
    size_t n = sv->num_qubits;
    size_t local_qubits = controls.count + targets.count;
    size_t local_dimension = (size_t)1 << local_qubits;
    size_t dimension = sv->dimension;
    size_t remaining_qubits = n - local_qubits;
    size_t remaining_dimension = (size_t)1 << remaining_qubits;
    const size_t *positions[local_qubits ? local_qubits : 1];
    for (size_t i = 0; i < controls.count; i++) positions[i] = &controls.indices[i];
    for (size_t i = 0; i < targets.count; i++) positions[controls.count + i] = &targets.indices[i];
    StateVector *out = malloc(sizeof(StateVector));
    if (!out) return NULL;
    out->num_qubits = n;
    out->dimension = dimension;
    out->state = matrix_create(dimension, 1);
    if (!out->state) {
        free(out);
        return NULL;
    }
    double complex *input = malloc(local_dimension * sizeof(double complex));
    double complex *output = malloc(local_dimension * sizeof(double complex));
    if (!input || !output) {
        free(input);
        free(output);
        statevector_free(out);
        return NULL;
    }
    size_t *remaining = malloc(remaining_qubits * sizeof(size_t));
    if (!remaining && remaining_qubits != 0) {
        free(input);
        free(output);
        statevector_free(out);
        return NULL;
    }
    size_t r = 0;
    for (size_t q = 0; q < n; q++) {
        bool used = false;
        for (size_t i = 0; i < local_qubits; i++) {
            if (*positions[i] == q) {
                used = true;
                break;
            }
        }
        if (!used)
            remaining[r++] = q;
    }
    for (size_t block = 0; block < remaining_dimension; block++) {
        size_t base = 0;
        for (size_t i = 0; i < remaining_qubits; i++) {
            size_t bit = (block >> (remaining_qubits - 1 - i)) & 1;
            if (bit)
                base |= (size_t)1 << (n - 1 - remaining[i]);
        }
        for (size_t local = 0; local < local_dimension; local++) {
            size_t global = base;
            for (size_t i = 0; i < local_qubits; i++) {
                size_t bit =(local >> (local_qubits - 1 - i)) & 1;
                if (bit) global |= (size_t)1 << (n - 1 - *positions[i]);
            }
            input[local] = sv->state->d[global];
        }
        for (size_t i = 0; i < local_dimension; i++) {
            output[i] = 0.0;
            for (size_t j = 0; j < local_dimension; j++) {
                output[i] += gate->m->d[i * local_dimension + j] * input[j];
            }
        }
        for (size_t local = 0; local < local_dimension; local++) {
            size_t global = base;
            for (size_t i = 0; i < local_qubits; i++) {
                size_t bit =(local >> (local_qubits - 1 - i)) & 1;
                if (bit) global |= (size_t)1 << (n - 1 - *positions[i]);
            }
            out->state->d[global] = output[local];
        }
    }
    free(remaining);
    free(input);
    free(output);
    return out;
}