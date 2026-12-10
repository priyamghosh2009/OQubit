import oqubit
#Checking OQubit Version
print(oqubit.version())

# Creating a Qubit |0> using OQubit
q=oqubit.create(oqubit.qubit.zero())
print(q.alpha)
print(q.beta)

# Creating a custom Qubit using OQubit
q1=oqubit.create(90+10j,77j)
print(q1.alpha)
print(q1.beta)

# Normalizing a custom Qubit
print(q1.is_normalized())
# If False
q1.normalize()
print(q1.alpha)
print(q1.beta)

# Calculating Probability of a Qubit
print("P(0):",oqubit.probability.prob_q0(q1))
print("P(1):",oqubit.probability.prob_q1(q1))
print(oqubit.probability.prob_q0(q1)+oqubit.probability.prob_q1(q1))