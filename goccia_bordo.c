/* Uso:          ./goccia L N g nsweeps regola seed
 * Output:       t msd S  (condizione iniziale e poi una riga ogni stride sweep)
 * Compilazione: gcc -Wall -O2 goccia_bordo.c -o goccia_bordo -lm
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
  int L, regola;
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

void bordo(Particella *p, Sistema *sist) {
  int succ = -1;
  do{
  int dir = (int)(4*drand48());
  if(dir==0 && p->x<(sist->L-1)){p->x++; succ=1;}
  if(dir==1 && p->x>0){p->x--; succ=1;}
  if(dir==2 && p->y>0){p->y--; succ=1;}
  if(dir==3 && p->y<(sist->L-1)){p->y++; succ=1;}
  }while(succ<0);
}

/* Entropia a grana grossa: la scatola e' divisa in (L/lc)^2 celle di lato
 * lc; se n_i e' il numero di particelle nella cella i e P_i = n_i / N,
 *     S = - sum_i P_i log P_i
 * dove le celle vuote non contribuiscono. L'array conteggi, gia' allocato nel
 * main, ha un elemento per ogni cella: usatelo per contare le n_i (ricordate
 * di azzerarlo). 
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

double media(Punto *p, int N){
  for(int i=0; i<N; i++){
    double xm+=p[i].x-p[i].x0;
  }
  return xm/N;
  }

double MSD(Particella *p, int N){
  double square=0.;
  for(int i=0; i<N; i++){
    square+=(p[i].x-p[i].x0)*(p[i].x-p[i].x0) + (p[i].y-p[i].y0)*(p[i].y-p[i].y0);
  }
  return square/N;
}*/

void (*modello) (Particella *p, Sistema *sist);

int main(int argc, char *argv[]) {
    if(argc != 7) {
        fprintf(stderr, "Uso: %s L N g nsweeps regola seed\n", argv[0]);
        return 1;
    }
    int L = atoi(argv[1]);
    int N = atoi(argv[2]);
    int g = atoi(argv[3]);
    int nsweeps = atoi(argv[4]);
    int regola = atoi(argv[5]);
    int seed = atoi(argv[6]);
    if(L <= 0 || N <= 0 || g <= 0 || g > L || nsweeps < 0 || regola<0 || regola>1 ) {
        fprintf(stderr, "Errore: servono L, N, g, nsweeps positivi, regola=(0 o 1)\n");
        return 1;
    }

    Sistema sist = {L, regola};
    if(regola==0){modello=passo;}
    else if(regola==1){modello=bordo;}
    /* un elemento per ogni particella e uno per ogni cella */
    Particella *p = malloc(N * sizeof(Particella));
    // int *conteggi = malloc((L / lc) * (L / lc) * sizeof(int));
    if(p == NULL) {
        fprintf(stderr, "Errore: memoria insufficiente\n");
        return 1;
    }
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

    for(int n = 0; n < nsweeps; n++) {
      for(int i=0; i<N; i++){
                int k = (int) (N * drand48());
                modello(&p[k], &sist);
            }
    }
 for(int i = 0; i < N; i++) {
    printf("%d %d\n", p[i].x, p[i].y );
 }
 free(p);
 return 0;
}
