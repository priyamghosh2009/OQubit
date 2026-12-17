#include "measure.hpp"

namespace oq {

// --------------------------------
// Measure individual qubit
// --------------------------------

int Measure::qubit(Qubit& q) {

    if (!q.handle)
        return -1;

    return ::measure_qubit(q.handle);
}


// --------------------------------
// Measure a qubit in statevector
// --------------------------------

int Measure::statevector(StateVector& sv, size_t qubit) {

    if (!sv.handle)
        return -1;

    return ::measure_statevector(sv.handle, qubit);
}


// --------------------------------
// Measure all qubits
// --------------------------------

bool Measure::all(
    StateVector& sv,
    std::vector<int>& results,
    size_t count
) {

    if (!sv.handle)
        return false;

    results.resize(count);

    return ::measure_all(
        sv.handle,
        results.data(),
        count
    );
}

}