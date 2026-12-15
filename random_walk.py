import matplotlib.pyplot as plt
import numpy as np
errori=[]
D_values=[]
color=["green", "m", "deeppink"]
files=[1,2,3]
seeds=[3, 35, 67]
for c, f, s in zip(color, files, seeds):
     t, x, msd = np.loadtxt(f"randomwalk{f}.dat", unpack=True)
     plt.loglog(t, msd, color=c, label=f"seed={s}")
     coeff = np.polyfit(t, msd, 1)
     print("Pendenza MSD vs t: ",coeff[0])
     D_values.append(coeff[0]/2)
D_medio=np.mean(D_values)
D_err=np.std(D_values, ddof=1)
print(f"Stima di D +- sigma_D: {D_medio:.4f} +- {D_err:.4f}")
plt.xlabel("Tempo (s)")
plt.ylabel(r"MSD ($m^2$)")
plt.legend()
plt.grid()
plt.title("MSD in funzione del tempo in scala doppio logaritmica")
plt.savefig("MSD_random.png")
plt.show()

for c, f, s in zip(color, files, seeds):
     t, x, msd = np.loadtxt(f"randomwalk{f}.dat", unpack=True)
     plt.plot(t, x, color=c, label=f"seed={s}")
     y = np.sqrt(t/10000)
     plt.plot(t, y, color=c, linestyle="-.", linewidth="0.6", label=r"y=$\sqrt{t/nwalks}$")
     plt.plot(t, -y, color=c, linestyle="--", linewidth="0.6", label=r"y=$-\sqrt{t/nwalks}$")
     plt.xlabel("Tempo (s)")
     plt.ylabel(r"Posizione ($m$)")
     plt.legend()
     plt.grid()
     plt.title(r"Posizione media degli $nwalks=10^4$ camminatori")
     plt.savefig(f"mean_x{f}.png")
     plt.show() 


      
colors=["green", "m", "deeppink", "cyan", "rebeccapurple"]
files1=[1,2,3,4,5]
seed=[3, 35, 67, 82, 120]
for c, f, s in zip(colors, files1, seed):
     t, x, msd = np.loadtxt(f"confronto{f}.dat", unpack=True)
     plt.plot(t, x, color=c, label=f"seed={s}")
plt.xlabel("Tempo (s)")
plt.ylabel(r"Posizione ($m$)")
plt.legend()
plt.grid()
plt.title("Traiettoria singolo camminatore per seed diversi")
plt.savefig(f"particella{f}.png")
plt.show()
