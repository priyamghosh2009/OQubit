#include <oqubit.hpp>
#include <iostream>
int main() {
   oq::StateVector sv = oq::Algorithm::bernstein_vazirani();
    sv.print();
return 0;
}
