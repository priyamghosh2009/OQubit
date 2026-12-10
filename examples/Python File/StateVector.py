import oqubit
# Check OQubit Version
print(oqubit.version())
# StateVector initialize of 2 Qubits
sv=oqubit.statevector.create(oqubit.create(oqubit.qubit.zero()),oqubit.create(oqubit.qubit.zero()))
sv.print()
print(sv.num_qubits)
print(sv.dimension)
# StateVector initialize of 3 Qubits
sv=oqubit.statevector.create(oqubit.create(oqubit.qubit.zero()),oqubit.create(oqubit.qubit.one()),oqubit.create(oqubit.qubit.zero()))
sv.print()
print(sv.num_qubits)
print(sv.dimension)
#Probability of an Statevector
print(oqubit.probability.prob_sv("010", sv))