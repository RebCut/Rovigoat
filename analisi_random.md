Rebecca Cutrì 2256346
Random Walk
2.1)
Graficando l'MSD in scala doppio logaritmica si osserva una dipendenza lineare dell'MSD dal tempo, il grafico segue infatti una retta con pendenza 1. La dipendenza lineare dell'MSD da t è condizione del moto diffusivo, confermando quindi il regime di incrementi casuali e indipendenti. Il valore atteso di D è dx^2/2dt, che con dt=dx=1 è pari a 0.5. D si stima come la pendenza del fit lineare MSD vs t moltiplicata per 0.5; si è fatta la stima per 3 seed diversi, così da ottenere anche una deviazione standard su D; si ottiene pertanto:
Stima di D +- sigma_D: 0.4997+- 0.0016
La stima è pienamente compatibile con il valore teorico aspettato di D=0.5.
2.2)
Nel random walk il regime balistico non è presente poichè l'unico effetto che influsice sul moto delle singole particelle sono le interazioni istantanee con le molecole del fluido, il modello procede infatti per passi indipendenti dx a ogni passo temporale dt. Le singole traiettorie generate con diversi seed risultano irregolari, a causa appunto dell'andamento casuale. Confrontando con le traiettorie integrate con Langevin, il moto del random walk è comparabile al moto in condizione gamma=100 per langevin, poichè l'attrito consuma immediatamente la velocità inziale e il sistema entra dopo 0.01s nel regime diffusivo. Il modello del Random walk e di Langevin descrivono quindi lo stesso modello per scale temporali di t>>Tau_v. Per descrivere la particella di Langevin con gamma=KbT=1 e dt=10 mediante il modello del random walk, dx dovrebbe essere uguale a sqrt(20). Ho infatti D=KbT/gamma=1, quindi devo avere dx^2/2dt=1 -> dx^2=2dt -> dx=rad(20).

2.3)
Graficando <x> per simulazioni su dversi seed e confrontando l'andamento con le curve y=+-sqrt(t/nwalks) si osserva che le traiettorie descritte dalla media delle posizioni fluttuando prevalentemente dentro al range delimitato dalle due curve teoriche, anche se con delle eccezioni. La media teorica aspettata di <x>=0 vale per nwalks->infinito, perciò su 10^4 camminatori influisce la deviazione standard sulla  media campionaria, pari alla radice della varianza della media fratto il numero di camminatori; poichè la vraianza è pari all'MSD=2Dt=t, ho dev_std=rad(t/nwalks).

