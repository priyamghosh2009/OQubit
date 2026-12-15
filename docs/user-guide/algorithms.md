# OQubit --- Quantum Algorithms

This guide demonstrates the algorithm API currently exposed by OQubit.

> **Current scope:** The implementations are predefined demonstration
> circuits. Deutsch, Bernstein--Vazirani, and Deutsch--Jozsa currently
> use fixed circuit configurations; they do not yet accept arbitrary
> Boolean oracles or hidden bitstrings.

## 1. Import OQubit

``` python
import oqubit
```

## 2. Bell State

Create the Bell state using the predefined algorithm:

``` python
bell = oqubit.algorithms.apply(oqubit.algorithms.BELL_STATE)
bell.print()
```

The expected state is:

\[ \|`\Phi`{=tex}\^+`\rangle `{=tex}=
`\frac{|00\rangle + |11\rangle}{\sqrt{2}}`{=tex} \]

The two qubits are entangled. Measuring both repeatedly should produce
correlated outcomes.

## 3. Deutsch Algorithm

``` python
deutsch = oqubit.algorithms.apply(oqubit.algorithms.DEUTSCH)
deutsch.print()
```

The Deutsch algorithm is a two-qubit demonstration of distinguishing
constant and balanced Boolean functions. The current OQubit
implementation uses its predefined circuit.

## 4. Bernstein--Vazirani Algorithm

``` python
bv = oqubit.algorithms.apply(
    oqubit.algorithms.BERNSTEIN_VAZIRANI
)
bv.print()
```

The Bernstein--Vazirani algorithm demonstrates how a quantum circuit can
reveal information about a hidden bitstring. OQubit's current
implementation uses a fixed demonstration circuit rather than accepting
a user-provided bitstring.

## 5. Deutsch--Jozsa Algorithm

``` python
dj = oqubit.algorithms.apply(
    oqubit.algorithms.DEUTSCH_JOZSA
)
dj.print()
```

The Deutsch--Jozsa algorithm demonstrates distinguishing constant and
balanced functions under its promise. OQubit's current implementation
uses a predefined circuit.

## 6. Run all available algorithms

``` python
algorithms = {
    "Bell State": oqubit.algorithms.BELL_STATE,
    "Deutsch": oqubit.algorithms.DEUTSCH,
    "Bernstein–Vazirani": oqubit.algorithms.BERNSTEIN_VAZIRANI,
    "Deutsch–Jozsa": oqubit.algorithms.DEUTSCH_JOZSA,
}

for name, algorithm in algorithms.items():
    print(f"\n{name}")
    result = oqubit.algorithms.apply(algorithm)
    if result is None:
        print("Algorithm execution failed.")
    else:
        result.print()
```

## 7. Notes

-   `oqubit.algorithms.apply()` returns a StateVector object.
-   Use the returned object's `.print()` method to inspect the state.
-   The native C function returns `NULL` on failure; the Python wrapper
    should translate that into an exception.
-   The algorithm implementations initialize their own input states.
-   Algorithm parameters and configurable oracles can be added in a
    later API revision.
