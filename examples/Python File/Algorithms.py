import oqubit
# Bell State
bell = oqubit.algorithms.apply(oqubit.algorithms.BELL_STATE)
bell.print()
# Deutsch
deutsch = oqubit.algorithms.apply(oqubit.algorithms.DEUTSCH)
deutsch.print()
# Bernstein-Vazirani
bv = oqubit.algorithms.apply(oqubit.algorithms.BERNSTEIN_VAZIRANI)
bv.print()
# Deutsch-Jozsa
dj = oqubit.algorithms.apply(oqubit.algorithms.DEUTSCH_JOZSA)
dj.print()