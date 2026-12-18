/*
 * Esercitazione 8 - La goccia di latte: N camminatori indipendenti in una
 * scatola quadrata L x L.
 *
 * All'inizio le N particelle sono distribuite a caso nel quadrato di lato g
 * al centro della scatola (piu' particelle possono stare sullo stesso sito:
 * i camminatori sono indipendenti). A ogni tentativo si sceglie una
 * particella a caso e una delle quattro direzioni: se il passo porterebbe la
 * particella fuori dalla scatola il tentativo viene rifiutato e la particella
 * resta dov'e'. Uno sweep sono N tentativi ed e' l'unita' di tempo.
 *
 * Dovete:
 *   1. scrivere la funzione passo (random walk bidimensionale con la regola
 *      del rifiuto alle pareti);
 *   2. scrivere la funzione entropia;
 *   3. nel main, calcolare e stampare lo spostamento quadratico medio e
 *      l'entropia.
 * Cercate i TODO.
 *
 * Uso:          ./goccia L N g lc nsweeps stride seed
 * Output:       t msd S  (condizione iniziale e poi una riga ogni stride sweep)
 * Compilazione: gcc -Wall -O2 goccia.c -o goccia -lm
 */

#include <math.h>
#include <stdio.h>
#include <stdlib.h>

/* Lo stato di una particella: il sito occupato (0 <= x, y < L) e il sito
 * occupato all'istante iniziale. */
typedef struct {
    int x;
    int y;
    int x0;
    int y0;
} Particella;

/* Il lato della scatola. */
typedef struct {
    int L;
} Sistema;

/* Un tentativo di passo per la particella *p.
 * Usate UN SOLO numero casuale per la direzione:
 *     int dir = (int) (4 * drand48());
 * con dir = 0, 1, 2, 3 per un passo verso +x, -x, +y, -y.
 * Calcolate il sito di arrivo: se e' dentro la scatola (0 <= x, y < L)
 * spostate la particella, altrimenti il tentativo e' rifiutato e la
 * particella resta dov'e'. */
void passo(Particella *p, Sistema *sist) {
  int dir = (int)(4*drand48());
  if(dir==0 && p->x<(sist->L-1)){p->x++;}
  if(dir==1 && p->x>0){p->x--;}
  if(dir==2 && p->y>0){p->y--;}
  if(dir==3 && p->y<(sist->L-1)){p->y++;}
}

/* Entropia a grana grossa: la scatola e' divisa in (L/lc)^2 celle di lato
 * lc; se n_i e' il numero di particelle nella cella i e P_i = n_i / N,
 *     S = - sum_i P_i log P_i
 * dove le celle vuote non contribuiscono. L'array conteggi, gia' allocato nel
 * main, ha un elemento per ogni cella: usatelo per contare le n_i (ricordate
 * di azzerarlo). */
double entropia(Particella *p, int N, int L, int lc, int *conteggi) {
  double S=0.;
  double P=0.;
  for(int j=0; j<(L/lc)*(L/lc); j++){
    conteggi[j]=0;
  }
   
  for(int i=0; i<N; i++){
     int cx = (int)p[i].x/lc;
     int cy = (int)p[i].y/lc;
    conteggi[cy*(L/lc)+cx]++;
  }
  
  for(int k=0; k<(L/lc)*(L/lc); k++){
    if(conteggi[k]>0){
      P=(double)conteggi[k]/N;
    S-=P*log(P);
    }
  }
  return S;
}

/*double media(Punto *p, int N){
  for(int i=0; i<N; i++){
    double xm+=p[i].x-p[i].x0;
  }
  return xm/N;
  }*/

double MSD(Particella *p, int N){
  double square=0.;
  for(int i=0; i<N; i++){
    square+=(p[i].x-p[i].x0)*(p[i].x-p[i].x0) + (p[i].y-p[i].y0)*(p[i].y-p[i].y0);
  }
  return square/N;
}

int main(int argc, char *argv[]) {
    if(argc != 8) {
        fprintf(stderr, "Uso: %s L N g lc nsweeps stride seed\n", argv[0]);
        return 1;
    }
    int L = atoi(argv[1]);
    int N = atoi(argv[2]);
    int g = atoi(argv[3]);
    int lc = atoi(argv[4]);
    int nsweeps = atoi(argv[5]);
    int stride = atoi(argv[6]);
    int seed = atoi(argv[7]);
    if(L <= 0 || N <= 0 || g <= 0 || g > L || lc <= 0 || L % lc != 0 || nsweeps < 0 || stride <= 0) {
        fprintf(stderr, "Errore: servono L, N, g, lc, stride positivi, g <= L, lc divisore di L, nsweeps non negativo\n");
        return 1;
    }

    Sistema sist = {L};

    /* un elemento per ogni particella e uno per ogni cella */
    Particella *p = malloc(N * sizeof(Particella));
    int *conteggi = malloc((L / lc) * (L / lc) * sizeof(int));
    if(p == NULL || conteggi == NULL) {
        fprintf(stderr, "Errore: memoria insufficiente\n");
        return 1;
    }
    double msd=0., S=0.;
    srand48(seed);
    /* la goccia: le particelle sono distribuite a caso nel quadrato di lato g
     * al centro della scatola */
    int inizio = (L - g) / 2;
    for(int k = 0; k < N; k++) {
        p[k].x = inizio + (int) (g * drand48());
        p[k].y = inizio + (int) (g * drand48());
        p[k].x0 = p[k].x;
        p[k].y0 = p[k].y;
    }

    for(int n = 0; n <= nsweeps; n++) {
      if(n%stride==0){
	//x_mean=media(p, N);
	msd=MSD(p,N);
	S=entropia(p, N, L, lc, conteggi);
	printf(" %d  %.10e  %.10e\n", n, msd, S );
      }
        /* TODO: se n e' un multiplo di stride (compreso n = 0, cioe' la
         * condizione iniziale), calcolate lo spostamento quadratico medio
         * < (x - x0)^2 + (y - y0)^2 > sulle N particelle e l'entropia S,
         * chiamando la funzione entropia, e stampate una riga con tre
         * colonne, t msd S, con t = n e il formato %.10e. Conviene calcolare
         * lo spostamento quadratico medio in una funzione a parte. */

        if(n < nsweeps) {
            /* uno sweep: N tentativi, ogni volta su una particella scelta a caso */
            for(int i = 0; i < N; i++) {
                int k = (int) (N * drand48());
                passo(&p[k], &sist);
            }
        }
    }
    free(p);
    free(conteggi);
    return 0;
}
