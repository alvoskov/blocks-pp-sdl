import numpy as np
import scipy as sp
arr = np.loadtxt("pieces.csv", delimiter=",", dtype=float)
#arr = np.loadtxt("pieces_port.csv", delimiter=",", dtype=float)
O = arr.sum(1)
w = np.array([1, 2, 3, 3, 4,  4, 4, 4, 4, 4,  4, 1])
E = w / w.sum() * O.sum()
chi2emp = ((E - O)**2 / E).sum()
for i in range(len(O)):
    print(f"{i+1:3d} {O[i]:5.0f} {E[i]:5.1f}")
print(f"f(chi2emp)={sp.stats.chi2.cdf(chi2emp, 11)}")
print(f"chi2emp={chi2emp}")
