#include "gates.hpp"

#include <vector>

namespace oq {

// --------------------------------
// Initialization
// --------------------------------

bool Gate::init() {
    return ::gates_init();
}

void Gate::shutdown() {
    ::gates_free();
}


// --------------------------------
// Single-qubit gate implementation
// --------------------------------

bool Gate::apply_single(::Gate* gate, Qubit& q) {

    if (!gate || !q.handle)
        return false;

    ::Qubit* result = ::apply_single_gate(gate, q.handle);

    if (!result)
        return false;

    q.handle = result;

    return true;
}


// --------------------------------
// Multi-qubit gate implementation
// --------------------------------

bool Gate::apply_multi(
    ::Gate* gate,
    StateVector& sv,
    std::initializer_list<size_t> controls,
    std::initializer_list<size_t> targets
) {

    if (!gate || !sv.handle)
        return false;

    std::vector<size_t> control_indices(controls);
    std::vector<size_t> target_indices(targets);

    QubitIndices c {
        control_indices.size(),
        control_indices.empty() ? nullptr : control_indices.data()
    };

    QubitIndices t {
        target_indices.size(),
        target_indices.empty() ? nullptr : target_indices.data()
    };

    ::StateVector* result =
        ::apply_multi_gates(gate, sv.handle, c, t);

    if (!result)
        return false;

    sv.handle = result;

    return true;
}


// --------------------------------
// Single-qubit gates
// --------------------------------

bool Gate::ID(Qubit& q) {
    return apply_single(::ID, q);
}

bool Gate::H(Qubit& q) {
    return apply_single(::H, q);
}

bool Gate::X(Qubit& q) {
    return apply_single(::X, q);
}

bool Gate::Y(Qubit& q) {
    return apply_single(::Y, q);
}

bool Gate::Z(Qubit& q) {
    return apply_single(::Z, q);
}


// --------------------------------
// Controlled gates
// --------------------------------

bool Gate::CNOT(
    StateVector& sv,
    std::initializer_list<size_t> controls,
    std::initializer_list<size_t> targets
) {
    return apply_multi(::CNOT, sv, controls, targets);
}

bool Gate::CY(
    StateVector& sv,
    std::initializer_list<size_t> controls,
    std::initializer_list<size_t> targets
) {
    return apply_multi(::CY, sv, controls, targets);
}

bool Gate::CZ(
    StateVector& sv,
    std::initializer_list<size_t> controls,
    std::initializer_list<size_t> targets
) {
    return apply_multi(::CZ, sv, controls, targets);
}

bool Gate::CH(
    StateVector& sv,
    std::initializer_list<size_t> controls,
    std::initializer_list<size_t> targets
) {
    return apply_multi(::CH, sv, controls, targets);
}


// --------------------------------
// Multi-qubit gates
// --------------------------------

bool Gate::SWAP(
    StateVector& sv,
    std::initializer_list<size_t> targets
) {
    return apply_multi(::SWAP, sv, {}, targets);
}

bool Gate::TOFFOLI(
    StateVector& sv,
    std::initializer_list<size_t> controls,
    std::initializer_list<size_t> targets
) {
    return apply_multi(::TOFFOLI, sv, controls, targets);
}

bool Gate::CSWAP(
    StateVector& sv,
    std::initializer_list<size_t> controls,
    std::initializer_list<size_t> targets
) {
    return apply_multi(::CSWAP, sv, controls, targets);
}

}