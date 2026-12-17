
#pragma once

#include "oqubit.h"
#include "qubit.hpp"
#include <vector>
#include <utility>
#include <stdexcept>

namespace oq {

class StateVector {
private:
    friend class Gate;
    friend class Measure;
    friend class Algorithm;

    std::vector<Qubit> qubits;
    ::StateVector* handle = nullptr;

    explicit StateVector(::StateVector* ptr);

public:
    template<typename... Qubits>
    explicit StateVector(Qubits&&... q)
        : handle(nullptr)
    {
        static_assert(sizeof...(q) > 0,
                      "StateVector requires at least one qubit");

        qubits.reserve(sizeof...(q));

        (qubits.emplace_back(std::forward<Qubits>(q)), ...);

        std::vector<::Qubit*> native_qubits;
        native_qubits.reserve(qubits.size());

        for (const auto& q : qubits) {
            if (!q.handle)
                throw std::invalid_argument(
                    "StateVector received a qubit without a native handle"
                );

            native_qubits.push_back(q.handle);
        }

        handle = ::statevector_create_array(
            native_qubits.size(),
            native_qubits.data()
        );

        if (!handle)
            throw std::runtime_error(
                "Failed to create native OQubit StateVector"
            );
    }

    ~StateVector();

    StateVector(const StateVector&) = delete;
    StateVector& operator=(const StateVector&) = delete;

    StateVector(StateVector&& other) noexcept;
    StateVector& operator=(StateVector&& other) noexcept;

    size_t size() const;
    const Qubit& at(size_t index) const;

    double prob(const char* basis_state) const;
    void print() const;
};

}
