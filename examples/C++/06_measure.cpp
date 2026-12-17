#include "oqubit.hpp"
#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <iostream>
int main() {
    oq::Gate::init();
    std::srand(static_cast<unsigned>(std::time(nullptr)));
    oq::Qubit q = oq::Qubit::plus();
    int result = oq::Measure::qubit(q);
    std::cout << "Measurement: " << result << '\n';
    oq::StateVector sv(oq::Qubit::zero(),oq::Qubit::one());
    int result_q0 = oq::Measure::statevector(sv, 0);
    std::vector<int> results;
    oq::Measure::all(sv, results, 2);
    for (int r : results)
        std::cout << r << ' ';
    oq::Gate::shutdown();
}