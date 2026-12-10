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

void initialiser_tableau(stats_annee tab[MAX]){
for (int i = 0; i<MAX; i++){
  tab[i].nb_accidents = 0;
  tab[i].nb_mort = 0;
  tab[i].nb_blesses_grave = 0;
  tab[i].nb_blesses_leger = 0;
  tab[i].nb_indemne = 0;
}


  void annee_data(FILE *f, tab[i]) {

    CsvData *data;

    while ((data = recup_data(f)) != NULL) {

      switch case (data->year){
case 2005 : 
  ajoutertab(tab[0], data->);
  break;
case 2006 : 
  












