#include<qubit.hpp>
namespace oq{
// Native C pointer constructor
    Qubit::Qubit(::Qubit* ptr)
        : handle(ptr),
          alpha{},
          beta{}
    {}

    // C++ value constructor
    Qubit::Qubit(oq_complex a, oq_complex b)
        : handle(nullptr),
          alpha(a),
          beta(b)
    {}

    // Destructor
    Qubit::~Qubit() {
        // Add the native C cleanup function here if one exists.
    }

    // Move constructor
    Qubit::Qubit(Qubit&& other) noexcept
        : handle(other.handle),
          alpha(other.alpha),
          beta(other.beta)
    {
        other.handle = nullptr;
    }

    // Move assignment
    Qubit& Qubit::operator=(Qubit&& other) noexcept {
        if (this != &other) {
            // Release existing handle here if required.

            handle = other.handle;
            alpha = other.alpha;
            beta = other.beta;

            other.handle = nullptr;
        }

        return *this;
    }  Qubit Qubit::zero(){
        return Qubit(::zero());
    }
    Qubit Qubit::one(){
        return Qubit(::one());
    }
    Qubit Qubit::plus(){
        return Qubit(::plus());
    }
    Qubit Qubit::minus(){
        return Qubit(::minus());
    }
    Qubit Qubit::plus_i(){
        return Qubit(::plus_i());
    }
    Qubit Qubit::minus_i(){
        return Qubit(::minus_i());
    }
    Qubit Qubit::create(oq_complex alpha, oq_complex beta) {
    return Qubit(alpha, beta);
}
    double Qubit::prob_q0()const{
        return ::prob_q0(handle);
    }
    double Qubit::prob_q1()const{
        return ::prob_q1(handle);
    }
    double Qubit::alpha_real() const {
    return qubit_alpha_real(handle);
}

double Qubit::alpha_imag() const {
    return qubit_alpha_imag(handle);
}

double Qubit::beta_real() const {
    return qubit_beta_real(handle);
}

double Qubit::beta_imag() const {
    return qubit_beta_imag(handle);
}

bool Qubit::normalize() {
    return qubit_normalize(handle);
}

bool Qubit::is_normalized() const {
    return qubit_is_normalized(handle);
}

}