#include<stdio.h>
#include<stdlib.h>
#include<string.h>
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

void ajoutertab(stats_annee tab[a], int severity){
switch case(severity) :
case 1 : 
  tab[a].nb_indemne++;
  break;
case 2 : 
  tab[a].nb_mort++;
  break;
case 3 : 
  tab[a].








void annee_data(FILE *f, stats_annee tab[MAX]) {

    CsvData *data;
char dernierid[20] = fgets(
int derniere_anee = data->year
    while ((data = recup_data(f)) != NULL) {
int case = data->year-2005;
      if (case<20 && case>0){
ajoutertab(tab[case], data->sevirity);
    }
    if (strcmp(dernierid, collisionid) = 1 && data->year != derniere_annee){
      tab[case].nb_aciddents++;
    }
    
      
      free(data);
    }
close(csv);
  }










