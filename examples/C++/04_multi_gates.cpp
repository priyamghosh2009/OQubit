#include "oqubit.hpp"
#include<iostream>
int main() {
    oq::Gate::init();
    oq::StateVector sv(oq::Qubit::zero(),oq::Qubit::one(),oq::Qubit::zero());
    oq::Gate::CNOT(sv, {0}, {1});
    oq::Gate::TOFFOLI(sv, {0, 1}, {2});
    oq::Gate::SWAP(sv, {0, 2});
    oq::Gate::CSWAP(sv, {0}, {1, 2});
    sv.print();
    oq::Gate::shutdown();
}