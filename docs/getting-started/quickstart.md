# Quickstart

This guide introduces the basic workflow of OQubit using its quantum states, statevectors, gates, circuits, measurement tools, and algorithms.

## 1. Import OQubit

Start by importing the library:

```python
import oqubit
print(oqubit.version())
```

## 2. Create a Qubit

A qubit is represented by two complex amplitudes:

$$
|\psi\rangle = \alpha|0\rangle + \beta|1\rangle
$$

Create a qubit using  `oqubit.create`:

```python
q=oqubit.create(oqubit.qubit.zero())
print(q.alpha)
print(q.beta)
```

By default, OQubit **does not** normalizes the amplitudes.

You can also enable normalization:

```python
q=oqubit.create(90,10j)
print(q.is_normalized())
q.normalize()
print(q.alpha)
print(q.beta)
```

## 3. Use Standard Qubit States

OQubit provides class methods for commonly used states:

```python
zero = oqubit.qubit.zero()
one = oqubit.qubit.one()
plus = oqubit.qubit.plus()
minus = oqubit.qubit.minus()
i = oqubit.qubit.plus_i()
minus_i = oqubit.qubit.minus_i()
```
For example:
```python
q = oqubit.create(oqubit.qubit.plus())
print(q.alpha)
print(q.beta)
```
represents the `|+⟩` state:
$$
|+\rangle =
\frac{1}{\sqrt{2}}|0\rangle +
\frac{1}{\sqrt{2}}|1\rangle
$$

## 4. Inspect Measurement Probabilities

A qubit exposes its computational-basis probabilities:

```python
q=oqubit.create(oqubit.qubit.plus())
print(oqubit.probability.prob_q0(q))
print(oqubit.probability.prob_q1(q))
```

For `|+⟩`, both probabilities are approximately `0.5`.

## 5. Create a StateVector

Multiple qubits can be combined into a `StateVector`:

```python
q0 = oqubit.create(oqubit.qubit.zero())
q1 = oqubit.create(oqubit.qubit.one())
sv = oqubit.statevector.create(q0, q1)
sv.print()
```

This represents the two-qubit computational basis state:

$$
|01\rangle
$$

OQubit constructs the combined state using the tensor product of the individual qubit states.


## 6. Apply Gates to a StateVector

Quantum gates can be applied to a statevector through `StateVector.apply()`.

For example, a gate can be applied to a target qubit:

```python
import oqubit
q=oqubit.create(oqubit.qubit.zero())
h = oqubit.gates.H()
result = oqubit.gates.apply(h, q)
```

For controlled operations, specify both the control and target qubits according to the gate's API:

```python
q0=oqubit.qubit.zero()
sv2 = oqubit.statevector.create(oqubit.create(q0),oqubit.create(q0),oqubit.create(q0))
# CCNOT/TOFFOLI control 2, target 1
oqubit.gates.apply_sv(oqubit.gates.TOFFOLI(),sv2,controls=[0,1],targets=[2])
sv2.print()
```

The exact gate objects available depend on the OQubit release.

## Next Steps

Continue with the User Guide to learn more about individual OQubit components:

* [Qubits](../user-guide/qubits.md)
* [StateVectors](../user-guide/statevectors.md)
* [Gates](../user-guide/gates.md)