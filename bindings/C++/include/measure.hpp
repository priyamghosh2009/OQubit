#pragma once

#include "oqubit.h"
#include "qubit.hpp"
#include "statevector.hpp"

#include <vector>
#include <cstddef>

namespace oq {

class Measure {
public:

    // Measure an individual qubit
    static int qubit(Qubit& q);

    // Measure a specific qubit in a statevector
    static int statevector(StateVector& sv, size_t qubit);

    // Measure all qubits
    static bool all(
        StateVector& sv,
        std::vector<int>& results,
        size_t count
    );

};

}