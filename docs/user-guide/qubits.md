# Qubits

The `Qubit` class is the fundamental quantum-state representation in OQubit.

A single qubit is represented as:

$$
|\psi\rangle = \alpha|0\rangle + \beta|1\rangle
$$

where `α` and `β` are complex amplitudes.

For a normalized qubit:

$$
|\alpha|^2 + |\beta|^2 = 1
$$

## Importing `Qubit`

```python
import oqubit
```

## Creating a Qubit

A qubit can be created by providing its two amplitudes:

```python
q=oqubit.create(1,0)
```

This represents:

$$
|0\rangle
$$

You can also provide complex amplitudes:

```python
q = oqubit.create(90+100j,920+10j)
```

By default, OQubit  **does not** normalizes the supplied amplitudes.

## Normalization

The method normalize() is used to normalize the qubit.

```python
q =oqubit.create(1,1)
q.normalize()
print(q.alpha)
print(q.beta)
```

With normalization enabled, the state becomes:

$$
|\psi\rangle =
\frac{1}{\sqrt{2}}|0\rangle +
\frac{1}{\sqrt{2}}|1\rangle
$$

To keep the supplied amplitudes unchanged don't use the method normalize()

## Standard States

OQubit provides class methods for commonly used single-qubit states.

### Zero State

```python
q = oqubit.create(oqubit.qubit.zero())
```

Represents:

$$
|0\rangle
$$

### One State

```python
q = oqubit.create(oqubit.qubit.one())
```

Represents:

$$
|1\rangle
$$

### Plus State

```python
q = oqubit.create(oqubit.qubit.plus())
```

Represents:

$$
|+\rangle =
\frac{|0\rangle + |1\rangle}{\sqrt{2}}
$$

### Minus State

```python
q = oqubit.create(oqubit.qubit.minus())
```

Represents:

$$
|-\rangle =
\frac{|0\rangle - |1\rangle}{\sqrt{2}}
$$

### Positive Imaginary State

```python
q = oqubit.create(oqubit.qubit.plus_i())
```

### Negative Imaginary State

```python
q = oqubit.create(oqubit.qubit.minus_i())
```

These methods provide convenient access to commonly used states without manually specifying their amplitudes.

## Measurement Probabilities

OQubit class provides two probability properties for an Qubit:

```python
print(oqubit.probability.prob_q0(q))
print(oqubit.probability.prob_q1(q))
```

For example:

```python
q=oqubit.create(oqubit.qubit.plus_i())
print(oqubit.probability.prob_q0(q))
print(oqubit.probability.prob_q1(q))
```

For the `|+⟩` state, both values are:

```text
0.4999999999999999
0.4999999999999999
```

The probabilities correspond to measuring the qubit in the computational basis:

$$
P(0) = |\alpha|^2
$$

$$
P(1) = |\beta|^2
$$

## Qubits and StateVectors

A `Qubit` represents one quantum bit, while a `StateVector` represents the combined state of multiple qubits.

For example:

```python
import oqubit
q=oqubit.create(oqubit.qubit.zero())
q1=oqubit.create(oqubit.qubit.one())
sv=oqubit.statevector.create(q,q1)
sv.print()
```

This produces the two-qubit state:

$$
|01\rangle
$$

See [StateVectors](statevectors.md) for more information.

## Summary

### The Qubit type provides:

 * Native C-backed representation of individual qubit states.

 * Support for complex-valued probability amplitudes (alpha and beta).

 * Standard qubit states such as zero(), one(), plus(), and minus().

 * Access to individual probability amplitudes.

 * Qubit state normalization.

 * Computational-basis probability calculations through OQubit's probability module.

 * Integration with OQubit's statevector interface.

> The Qubit type serves as the fundamental building block of OQubit's Python interface, enabling users to represent individual qubits and construct multi-qubit statevectors.