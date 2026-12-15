import matplotlib.pyplot as plt
import numpy as np

D_values=[]
color=["green", "deeppink", "cyan", "m", "rebeccapurple"]
seed=[3, 15, 42, 67]
dati=[1,2,3,4]
for c, s, d in zip(color, seed, dati):
    t, msd, S = np.loadtxt(f"gocciaMSD{d}.dat", unpack=True)
    mask = t<1000
    plt.plot(t[1:], msd[1:], color=c, label=f"seed={s}")
    coeff = np.polyfit(t[mask], msd[mask], 1)
    D_values.append(coeff[0]/4)
plt.xlabel("Tempo (s)")
plt.ylabel(r"MSD ($m^2$)")
plt.grid()
plt.legend()
plt.title("MSD in funzione del tempo in scala lineare")
plt.show()

D = np.mean(D_values)
errD = np.std(D_values)
print("Stima di D +- sigma_D: ", {D:.4}, "+-", {errD:.4})

for c, s, d in zip(color, seed, dati):
    t, msd, S = np.loadtxt(f"gocciaMSD{d}.dat", unpack=True)
    plt.loglog(t[1:], msd[1:], color=c, label=f"seed={s}")
plt.xlabel("Tempo (s)")
plt.ylabel(r"MSD ($m^2$)")
plt.grid()
plt.legend()
plt.title("MSD in funzione del tempo in scala doppio logaritmica")
plt.show()
