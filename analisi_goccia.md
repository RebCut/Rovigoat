Rebecca Cutrì 2256346
Analisi goccia
1.1)
In scala lineare si osserva una dipendenza lineare dell'MSD dal tempo per i primi 10^3s circa, la curva segue infatti una retta di pendenza circa 1, calcolata con un fit sui primi 1000s. Il coefficente di diffusione D viene stimato a partire dal coefficente angolare del fit lineare sui primi 1000s, in cui l'MSD segue ancora una crescita lineare; la relazione teorica per il random walk bidimensionale impone MSD=4Dt, pertanto D sarà stimato come la pendenza m del fit fratto 4. Si è quindi fatta una media sulle D stimate per diversi seed, così da poter stimare l'errore campionario sulla media attraverso la deviazione standard:
Stima di D +- sigma_D: 0.2503 +- 0.0038
Il valore di D ottenuto sperimentalmente è pienamente compatibile con il valore aspettato di 1/4, con un'incertezza dell'1%.
Al crescere di t, invece, la curva si stabilizza invece al valore di circa 6400m^2 stimato con un fit lineare sui valori dell'MSD per t>25000s:
Coefficente angolare: 1.0011 m^2/s
MSD equilibrio: 6421.1435 +- 152.3560 m^2
L'MSD si stabilizza poichè il sistema è vincolato da una griglia bidimensionale L*L, pertanto a tempi lunghi le particelle avranno raggiunto la massima disperisione rispetto alla loro posizione inziale e la media di questa dispersione resterà stabile sul suo valore di equilibrio.
Il valore aspettato dell'MSD all'equilibrio è L^2/6=40000/6 che è circa 6600, perciò il valore stimato è pienamente compatibile.

1.2)
Graficando l'entropia in funzione del tempo in scala logaritmica, si osservano tre regimi:
-Nei primi passi si osserva una crescita lenta del valore dell'entropia, che parte da un valore iniziale S(0):1.3861; questo è dovuto al fatto che lo spostamento diffusivo è ancora piccolo rispetto all'area inziale di lato g=20 occupato dalle particelle nel loro stato iniziale.
Ci si aspetta che l'entropia abbia valore uguale al logaritmo del numer di celle occupate; le celle occupate sono inzialmente 2*2, e il valore inziale di 1.38 è proprio il logaritmo di 4.
-Per i successivi 10^4 passi circa, si osserva una crescita logaritmica dell'entropia, che caratterizza la fase di diffusione libera delle particelle rispetto all'area iniziale g*g fino ad arrivare alle celle ai bordi.
Sovrapponendo al grafico la nuvola gaussiana teorica di espansione libera di un gas perfetto in 2 dimensioni, l'andamento di S la segue durante appunto la fase di espansione.
-Da circa 10^4 passi in poi l'entropia si stabilizza ad un valore massimo, il suo valore di equilibrio S(eq):5.9714; questo è dovuto al fatto che in una griglia di dimensioni finite, l'entropia raggiunge il suo massimo livello quando le particelle hanno esplorato l'intera griglia e vi si distribuiscono uniformemente riempendo tutte le celle disposizione, cioè 400 di lato lc=10; il valore di S(eq) è, come ci si aspetta, molto vicino a log(400).
Calcolando il DeltaS=S(eq)-S(0)=4,5853, il valore ottenuto è molto vicino al valore di ln(A/A0)=4.6052, confermando che si tratta di un'espansione libera di un gas perfetto bidimensionale.  

1.3)
Con la regola del rifiuto delle pareti, le particelle hanno tutte la stessa probabilità 1/4 di spostarsi in una direzione valida, pertanto se per una particella sui bordi o negli angoli viene estratta una direzione non disponibile la particella non si sposta. Dal grafico si sserva una distribuzione uniforme su tutte le celle della griglia, infatti calcolando i rapporti tra la media di particelle nei bordi con la media nelle celle interne, e lo stesso rapporto con le particelle negli angoli si è ottenuto:
Metodo 0:
 Rapporto tra lati: 1.0055
 Rapporto tra angoli: 1.0293
 I rapporti assumono entrambi valore 1, indicando che la distribuzione delle particelle è uniforme sul reticolo.
 Con il metodo delle direzioni permesse, le particelle non hanno più tutte la stessa probabilità di spostarsi: se si trovano sui bordi o sugli angoli non avranno a disposizione le direzioni che escono dalle pareti, pertanto hanno probabilità di 1/3 per ogni direzione permessa sui bordi e 1/2 sugli angoli. A differenza del metodo del rifiuto, le particelle quindi hanno molta più probabilità di spostarsi dai bordi e dagli angoli ai siti interni e non viceversa, perciò si osserva una distribuzione non uniforme sul reticolo; i rapporti calcolati per questo metodo risultano:
Metodo 1:
 Rapporto tra lati: 0.7545
 Rapporto tra angoli: 0.5020
Il rapporti sono entrambi minori di 1, con il rapporto dei lati maggiore di quello degli angoli, indicando una concentrazione di particelle più alta nei siti interni rispetto a bordi e angoli, e una concentrazione minima agli angoli, confermando che se le probabilità di movimento per particella cambiano in base alla loro posizione sulla griglia il comportamento del sistema cambia significativamente. Ci si aspetta pertanto che il valore si Seq cambi con la scelta della regola delle direzioni disponibili, poichè la distribuzione delle particelle non è uniforme, più precisamente ci si aspetta che diminuisca; questa diminuzione non dovrebbe però essere significativa, poichè riguarda solo una diminuzione di probabilità che le particelle si trovino lungo i bordi, con anche una probabilità leggermente maggiore che si trovino nei siti interni.

1.4)
Il valore medio si S all'equilibrio, stimato sui valori di S dopo 10^4 passi, risulta essere vicino a 4 per entrambi i valori di N particelle:
Entropia media N=10^2: 3.7641455103522348
Entropia media N=10^3: 4.081046892186681
Il valore ln(M)=4.16