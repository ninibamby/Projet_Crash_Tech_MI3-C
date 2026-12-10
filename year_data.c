#include<stdio.h>
#include<stdlib.h>
#define MAX 20

typedef struct stats_annee{
  int nb_accident;
  int nb_mort;
  int nb_blesses_grave;
  int nb_blesses_leger;
  int nb_indemne;
}stats_annee;

void initialiser_tableau(sats_anne *tab[MAX]){
 tab->nb_accident = 0;
tab->nb_mort = 0;
tab-> nb_blesses_grave = 0;
tab-> nb_blesses_leger = 0;
tab-> nb_indemne = 0;
}












