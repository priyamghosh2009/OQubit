#include "statevector.hpp"
#include <utility>
#include <iostream>
#include <iomanip>
#include <cmath>
namespace oq {

StateVector::StateVector(::StateVector* ptr)
    : handle(ptr)
{}

StateVector::~StateVector() {
    if (handle) {
        ::statevector_free(handle);
        handle = nullptr;
    }
}

StateVector::StateVector(StateVector&& other) noexcept
    : qubits(std::move(other.qubits)),
      handle(other.handle)
{
    other.handle = nullptr;
}

StateVector& StateVector::operator=(StateVector&& other) noexcept {
    if (this != &other) {

        if (handle)
            ::statevector_free(handle);

        qubits = std::move(other.qubits);
        handle = other.handle;

        other.handle = nullptr;
    }

    return *this;
}

size_t StateVector::size() const {
    return qubits.size();
}

const Qubit& StateVector::at(size_t index) const {
    return qubits.at(index);
}

double StateVector::prob(const char* basis_state) const {
    return ::prob_sv(basis_state, handle);
}
void StateVector::print() const {
    if (!handle) {
        std::cout << "StateVector: null\n";
        return;
    }

    ::statevector_print(handle);
}
}
