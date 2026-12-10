import oqubit
# Check OQubit Version
print(oqubit.version())
# Qubit creation
q=oqubit.create(oqubit.qubit.zero())
# X Gate Apply
q_result=oqubit.gates.apply(oqubit.gates.X(), q)
print(q_result.alpha)
print(q_result.beta)
# Y Gate Apply
q_result=oqubit.gates.apply(oqubit.gates.Y(), q)
print(q_result.alpha)
print(q_result.beta)
# Z Gate Apply 
q_result=oqubit.gates.apply(oqubit.gates.Z(), q)
print(q_result.alpha)
print(q_result.beta)
# Hadamard Gate Apply
q_result=oqubit.gates.apply(oqubit.gates.H(), q)
print(q_result.alpha)
print(q_result.beta)
# Identity Gate Apply
q_result=oqubit.gates.apply(oqubit.gates.ID(), q)
print(q_result.alpha)
print(q_result.beta)


## StateVector Apply Gates
q0=oqubit.create(oqubit.qubit.zero())
q1 = oqubit.create(oqubit.qubit.one())
sv = oqubit.statevector.create(q0, q1)
sv.print()
# CX / CNOT GATE
oqubit.gates.apply_sv(oqubit.gates.CNOT(),sv,controls=[1],targets=[0])
sv.print()

# CY Gate 

oqubit.gates.apply_sv(oqubit.gates.CY(),sv,controls=[1],targets=[0])
sv.print()

# CZ Gate

oqubit.gates.apply_sv(oqubit.gates.CZ(),sv,controls=[1],targets=[0])
sv.print()

#CH Gate

oqubit.gates.apply_sv(oqubit.gates.CH(),sv,controls=[1],targets=[0])
sv.print()

#SWAP Gate

oqubit.gates.apply_sv(oqubit.gates.CH(),sv,targets=[0,1])
sv.print()

#StateVector with Three Qubit

q0=oqubit.create(oqubit.qubit.zero())
q1 = oqubit.create(oqubit.qubit.one())
sv = oqubit.statevector.create(q0, q1,q1)
sv.print()

# CSWAP Gate

oqubit.gates.apply_sv(oqubit.gates.CSWAP(),sv,controls=[0],targets=[1,2])
sv.print()

#CCX Gate

oqubit.gates.apply_sv(oqubit.gates.CNOT(),sv,controls=[0],targets=[2])
sv.print()