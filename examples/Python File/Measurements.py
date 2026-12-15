import oqubit
q = oqubit.qubit.plus()
result = oqubit.measure(q)
print(result)
sv = oqubit.statevector.create(oqubit.create(oqubit.qubit.one()),oqubit.create(oqubit.qubit.zero()))
result = sv.measure(1)
print(result)
results = sv.measure_all()
print(result)