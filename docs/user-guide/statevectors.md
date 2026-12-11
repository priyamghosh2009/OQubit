# StateVectors

The `StateVector` represents the quantum state of a multi-qubit system in OQubit.

A statevector contains the amplitudes of all computational-basis states of a quantum system.

For `n` qubits, a statevector contains:

$$
2^n
$$

complex amplitudes.

## Importing `OQubit`

```python
import oqubit
```

## Creating a StateVector

A StateVector can be created from a list of Qubit :

```python
q0=oqubit.create(oqubit.qubit.zero())
q1=oqubit.create(oqubit.qubit.one())
sv=oqubit.statevector.create(q0,q1)
sv.print()
print(sv.num_qubits)
print(sv.dimension)
```

The resulting system represents:

$$
|0\rangle \otimes |1\rangle = |01\rangle
$$

OQubit combines the individual qubit states using the tensor product.


## Multi-Qubit Systems

For example, four qubits can be combined into a single statevector:

```python
sv=oqubit.statevector.create(q0,q1,q0,q1)
sv.print()
```

This represents:

$$
|0101\rangle
$$

The number of amplitudes in the resulting statevector is:

$$
2^4 = 16
$$

## Qubit Indexing

Qubits are identified by their indices in the StateVector.

For example:

```python
sv=oqubit.statevector.create(
    q0, # Index 0
    q1, # Index 1
    q0 # Index 2
)
```

The system contains three qubits:

```text
0 → |0⟩
1 → |1⟩
2 → |0⟩
```

An operation targeting the third qubit would use:

```python
targets=[2]
```

## Tensor Product

The tensor product is fundamental to OQubit's multi-qubit representation.

For two qubits:

$$
|\psi\rangle =
|\psi_0\rangle \otimes |\psi_1\rangle
$$

For example:

$$
|0\rangle \otimes |1\rangle = |01\rangle
$$

The dimension of the resulting statevector doubles with every additional qubit.

| Qubits | Amplitudes |
| -----: | ---------: |
|      1 |          2 |
|      2 |          4 |
|      3 |          8 |
|      4 |         16 |
|      n |      $2^n$ |

## Computational-Basis States

A computational-basis state contains one non-zero amplitude.

For example:

```python
sv=oqubit.statevector.create(
    q0,
    q1,
)
```

represents:

$$
|01\rangle
$$

Its amplitude for `|01⟩` is `1`, while the amplitudes of the other computational-basis states are `0`.

## Summary

`StateVector` provides the multi-qubit state representation used by a Qubit.

Key concepts include:

* A `StateVector` is constructed from Qubit(s) using `oqubit.statevector.create(q)`.
* Qubit states are combined using tensor products.
* An `n`-qubit system has `2^n` amplitudes.
* Statevectors can be measured and used as the underlying state of quantum circuits.