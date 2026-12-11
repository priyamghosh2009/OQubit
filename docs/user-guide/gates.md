# Gates

Quantum gates are mathematical operations that transform quantum states.

In OQubit, gates are represented as operators and can be applied to both `Qubit` and `StateVector` to evolve a quantum system.

## Importing OQubit Library

```python
import oqubit
```

## Single-Qubit Gates

Single-qubit gates operate on one target qubit.

A single-qubit gate can be applied to a Qubit by using the `oqubit.gates.apply(gate,qubit)`:

```python
q=oqubit.create(oqubit.qubit.zero())
q_result=oqubit.gates.apply(oqubit.gates.X(),q)
print(q_result.alpha)
print(q_result.beta)
```

## Multi-Qubit Gates

Multi-qubit gates operate on multiple target qubits.

When applying a multi-qubit operation, provide the required target qubits:

```python
oqubit.gates.apply_sv(
    oqubit.gates.CNOT(),
    sv,
    controls=[0],
    targets=[2]
)
```

The number of target qubits must match the dimensions required by the gate.

## Applying a Gate


The general form is:

```python
oqubit.gates.apply_sv(
    gate,
    StateVector,
    controls=[...],
    targets=[...]
)
```

For operations without control qubits, only `targets` are required:

```python
oqubit.gates.apply_sv(
    oqubit.gates.CNOT(),
    sv,
    targets=[...]
)
```

For controlled operations:

```python
oqubit.gates.apply_sv(
    oqubit.gates.CNOT(),
    sv,
    controls=[...],
    targets=[...]
)
```

The `controls` argument is used when the operation requires control qubits.

## Gate Operators

Internally, a quantum gate can be represented by a matrix operator.

For a single-qubit gate:

$$
U =
\begin{bmatrix}
u_{00} & u_{01} \\
u_{10} & u_{11}
\end{bmatrix}
$$

Applying the gate to a qubit state is expressed as:

$$
|\psi'\rangle = U|\psi\rangle
$$

For multi-qubit systems, OQubit expands the operation to act on the appropriate dimensions of the complete statevector.

## Gate Validation

OQubit validates the relationship between an operation and the supplied qubit indices.

For example, an operation requiring a particular number of targets should not be applied with an incompatible number of target qubits.

This helps detect invalid qubit or statevector operations early.

## Summary

OQubit's gate system is organized around three main categories:

* **Single-qubit gates** — operations acting on one target.
* **Multi-qubit gates** — operations acting on multiple qubits.
* These are accessed through `oqubit.gates.apply()` and `oqubit.gates.apply_sv()`