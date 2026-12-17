#include <oqubit.hpp>
#include<iostream>
int main() {
    oq::StateVector sv(
        oq::Qubit::zero(),
        oq::Qubit::one(),
        oq::Qubit::zero()
    );
    double p = sv.prob("010");
    std::cout<<p;
    sv.print();
    return 0;
}