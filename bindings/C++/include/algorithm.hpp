#pragma once

#include "oqubit.h"
#include "statevector.hpp"

namespace oq {

enum class AlgorithmType {
    BellState,
    Deutsch,
    BernsteinVazirani,
    DeutschJozsa
};

class Algorithm {
public:

    static StateVector apply(AlgorithmType algo);

    static StateVector bell_state();
    static StateVector deutsch();
    static StateVector bernstein_vazirani();
    static StateVector deutsch_jozsa();

private:
    static ::ALGORITHM_TYPE convert(AlgorithmType algo);
};

}