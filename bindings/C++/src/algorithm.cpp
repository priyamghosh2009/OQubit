#include "algorithm.hpp"
#include <stdexcept>

namespace oq {

::ALGORITHM_TYPE Algorithm::convert(AlgorithmType algo) {

    switch (algo) {

        case AlgorithmType::BellState:
            return ALGORITHM_BELL_STATE;

        case AlgorithmType::Deutsch:
            return ALGORITHM_DEUTSCH;

        case AlgorithmType::BernsteinVazirani:
            return ALGORITHM_BERNSTEIN_VAZIRANI;

        case AlgorithmType::DeutschJozsa:
            return ALGORITHM_DEUTSCH_JOZSA;

        default:
            throw std::invalid_argument("Unknown quantum algorithm");
    }
}

StateVector Algorithm::apply(AlgorithmType algo) {

    ::StateVector* result =
        ::apply_algorithm(convert(algo));

    if (!result)
        throw std::runtime_error("OQubit algorithm execution failed");

    return StateVector(result);
}

StateVector Algorithm::bell_state() {
    return apply(AlgorithmType::BellState);
}

StateVector Algorithm::deutsch() {
    return apply(AlgorithmType::Deutsch);
}

StateVector Algorithm::bernstein_vazirani() {
    return apply(AlgorithmType::BernsteinVazirani);
}

StateVector Algorithm::deutsch_jozsa() {
    return apply(AlgorithmType::DeutschJozsa);
}

}