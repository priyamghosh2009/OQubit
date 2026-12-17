#include "oqubit.hpp"
#include<iostream>
int main() {
    oq::Gate::init();
    oq::Qubit q = oq::Qubit::zero();
    oq::Gate::H(q);
    oq::Gate::X(q);
    oq::Gate::Z(q);
    std::cout<<q.alpha_real()<<"\t"<<q.alpha_imag()<<"\n";
    std::cout<<q.beta_real()<<"\t"<<q.beta_imag();
    oq::Gate::shutdown();
}