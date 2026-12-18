Rebecca Cutrì 2256346
Langevin
1.1)
Per gamma=100, il tempo Tau_v = m/gamma è 0.01; questo comporta che la velocità inziale della particella viene dimenticata dopo 0.01 secondi, e l'effetto dominante risulta quello delle fluttuazioni casuali. Si osservano infatti traiettroie non uniformi che risentono delle "schicchere" delle molecole del fluido. Per seed diversi le traiettorie dipendono dalla realizzazione della componente casuale e seguono pertanto andamenti diversi, ma la media delle traiettorie si tiene circa costante intorno alla posizione inziale, come ci si aspetta dalla legge teorica <Delta_W>=0; poichè la velocità inziale è pari a 1, la posizione iniziale sarà x(0)=v0/gamma=0.01 e lo spostamento medio atteso pari a zero significa che le traiettorie, benchè con andamenti diversi a causa dei diversi seed, tenderanno ad avere una media pari a 0.01
Per gamma=0.01, il tempo Tau_v è proprio 10s, cioè il tempo per cui è stata integrato il sistema. Si osserva infatti un moto di tipo balistico, poichè la velocità iniziale non è ancora stata dimenticata ed è l'effetto predominante. Poichè l'ampiezza delle fluttuazioni casuali è proporzionale a gamma, essa è ridotta per gamma=0.01 e 

1.2)
Sovrapponendo al grafico dell'MSD in funzione del tempo in scala doppio logaritmica le rette teoriche, si osserva che per tempi brevi l'MSD segue l'andamento di (v_0)^2*t^2, quindi in accordo con il modello teorico si trova in regime balstico, a una pendenza pari a 2. Per tempi maggiori segue invece la retta MSD=2Dt, confermando l'andamento diffusivo per tempi >> Tau_v, con pendenza 1. Il passaggio da un regime all'altro viene individuato al tempo t=1.99; uguagliando infatti i due andamenti asintotici si ottiene t=2D/v0^2, che per D=v0=1 è proprio 2.

1.3)
Il coefficiente di diffusione viene stimato per le 4 coppie di parametri (gamma, KbT):
D +- sigma_D:  {0.9994257969567433} +- {0.01267266376601947}
D +- sigma_D:  {0.4997128984784403} +- {0.006336331883337982}
D +- sigma_D:  {1.975321135108497} +- {0.038781696714164995}
D +- sigma_D:  {1.9767229941933762} +- {0.03749247363917132}
nel regime diffusivo, a t>>Tau_v=m/sigma, la particella ha perso memoria della velocità inziale a causa dell'attrito e il suo moto è influenzato dagli urti casuali con le molecole del fluido. Il coefficiente di diffusione D quantifica lo spostamento quadratico medio, e si stima nella teoria con la relazione di Einstein D=KbT/gamma; per valori diversi dei due fattori, si osserva che D ha una dipendenza lineare dal rapporto KbT/gamma, infatti per i valori di (gamma, KbT) pari a (0.5, 1) e (1, 2) il coefficiente risulta uguale e pari a 2.