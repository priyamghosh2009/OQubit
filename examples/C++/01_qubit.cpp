#include<oqubit.hpp>
#include<iostream>
int main(){
oq::Qubit a=oq::Qubit::zero();
std::cout << a.alpha_real() << '\t'<<a.alpha_imag()<<"*I"<<"\n";
std::cout << a.beta_real() << '\t'<<a.beta_imag()<<"*I"<<"\n";
return 0;
}