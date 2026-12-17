#pragma once
#include "oqubit.h"
namespace oq {
class Qubit {
private:
friend class Gate;
friend class Measure;
friend class StateVector;
    ::Qubit* handle;
    explicit Qubit(::Qubit* ptr);
public:
    oq_complex alpha;
    oq_complex beta;
    ~Qubit();
    Qubit(const Qubit&) = delete;
    Qubit(oq_complex a, oq_complex b);
    Qubit& operator=(const Qubit&) = delete;
    Qubit(Qubit&& other) noexcept;
    Qubit& operator=(Qubit&& other) noexcept;
    static Qubit zero();
    static Qubit one();
    static Qubit plus();
    static Qubit minus();
    static Qubit plus_i();
    static Qubit minus_i();
    static Qubit create(oq_complex alpha, oq_complex beta);
    double prob_q0() const;
    double prob_q1() const;
    double alpha_real() const;
    double alpha_imag() const;
    double beta_real() const;
    double beta_imag() const;
    bool normalize();
    bool is_normalized() const;
};

}