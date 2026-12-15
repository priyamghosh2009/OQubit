# OQubit --- Quantum Measurements

This guide demonstrates the measurement API currently exposed by OQubit.

## 1. Import OQubit

``` python
import oqubit
```

## 2. Measure a single qubit

Prepare a qubit in the plus state and measure it:

``` python
q = oqubit.qubit.plus()
result = oqubit.measure(q)

print("Measurement:", result)
```

The plus state is an equal superposition of (\|0`\rangle`{=tex}) and
(\|1`\rangle`{=tex}), so an ideal measurement returns either `0` or `1`.

## 3. Measure a computational-basis qubit

``` python
q0 = oqubit.qubit.zero()
q1 = oqubit.qubit.one()

print("Measure |0>:", oqubit.measure(q0))
print("Measure |1>:", oqubit.measure(q1))
```

These basis states should return their corresponding outcomes, assuming
the qubits are prepared correctly.

## 4. Create and measure a StateVector

``` python
q0 = oqubit.qubit.plus()
q1 = oqubit.qubit.plus()

sv = oqubit.statevector.create(q0, q1)
sv.print()
```

Measure one qubit by its index:

``` python
result = sv.measure(0)
print("Qubit 0 measurement:", result)

sv.print()
```

StateVector measurement collapses the state according to the measurement
outcome. The statevector is therefore changed by the measurement.

## 5. Measure all qubits

``` python
q0 = oqubit.qubit.plus()
q1 = oqubit.qubit.plus()

sv = oqubit.statevector.create(q0, q1)

results = sv.measure_all()
print("Measurement results:", results)
```

`measure_all()` returns the measured bits as a list. The measurement is
performed on the statevector and collapses it to the resulting basis
state.

## 6. Repeated measurements

To collect multiple samples, create a fresh statevector for each shot:

``` python
from collections import Counter

shots = 1000
counts = Counter()

for _ in range(shots):
    q0 = oqubit.qubit.plus()
    q1 = oqubit.qubit.plus()
    sv = oqubit.statevector.create(q0, q1)

    outcome = sv.measure_all()
    bitstring = "".join(str(bit) for bit in outcome)
    counts[bitstring] += 1

print(counts)
```

A fresh statevector is created for each shot because measurement
collapses the state. Re-measuring the same collapsed state does not
produce an independent sample.

## 7. Bell-state measurement correlations

``` python
from collections import Counter

shots = 1000
counts = Counter()

for _ in range(shots):
    bell = oqubit.algorithms.apply(oqubit.algorithms.BELL_STATE)
    outcome = bell.measure_all()
    bitstring = "".join(str(bit) for bit in outcome)
    counts[bitstring] += 1

print(counts)
```

For the Bell state ((\|00`\rangle `{=tex}+
\|11`\rangle`{=tex})/`\sqrt{2}`{=tex}), ideal measurements produce
correlated results: `00` or `11`. Small differences in their counts are
expected due to sampling.

## 8. Notes

-   `oqubit.measure(q)` measures a single qubit.
-   `sv.measure(index)` measures one qubit in a StateVector.
-   `sv.measure_all()` measures all qubits and returns their outcomes.
-   Measurement changes/collapses the measured quantum state.
-   Use a newly prepared state for each independent shot.
-   The order of bits in a returned list follows the OQubit StateVector
    measurement convention.
