#include "year_data.h"
#include <stdlib.h>
#include <string.h>


#define MAX 20
#define BLEU    "\033[1;34m"
#define CYAN    "\033[1;36m"
#define VERT    "\033[1;32m"
#define ROUGE   "\033[1;31m"
#define JAUNE   "\033[1;33m"
#define RESET   "\033[0m"


typedef struct stats_annee{
  int nb_accident;
  int nb_mort;
  int nb_blesses_grave;
  int nb_blesses_leger;
  int nb_indemne;
}stats_annee;

void initialiser_tableau(stats_annee tab[MAX]){
for (int i = 0; i<MAX; i++){
  tab[i].nb_accident = 0;
  tab[i].nb_mort = 0;
  tab[i].nb_blesses_grave = 0;
  tab[i].nb_blesses_leger = 0;
  tab[i].nb_indemne = 0;
}
}

void ajoutertab(stats_annee *tab, int severity){

  switch (severity){
case 1 : 
  tab->nb_indemne++;
  break;
case 2 : 
  tab->nb_mort++;
  break;
case 3 : 
  tab->nb_blesses_grave++;
  break;
case 4 :
  tab->nb_blesses_leger++;
  break;
  
default : 
  return;
}
}






void annee_data(FILE *f, stats_annee tab[MAX]) {

    CsvData *data;

    char dernierid[20] = "";
    int derniere_annee = -1;

    while ((data = recup_data(f)) != NULL) {

        int indice = data->year - 2005;

if (indice >= 0 && indice < MAX) {

            ajoutertab(&tab[indice], data->severity);

if (strcmp(dernierid, data->collision_id) != 0
                || data->year != derniere_annee) {

                tab[indice].nb_accident++;
    }

strcpy(dernierid, data->collision_id);
 derniere_annee = data->year;
   }

  free(data);
    }

    close_csv(f);
}


void afficher_stats(stats_annee tab[MAX], int annee) {

    int indice = annee - 2005;

    printf("\n");
    printf(BLEU "================================================\n" RESET);
    printf(CYAN "          STATISTIQUES DES ACCIDENTS\n" RESET);
    printf(BLEU "================================================\n" RESET);

    printf(JAUNE "                  ANNEE : %d\n" RESET, annee);

    printf(BLEU "------------------------------------------------\n" RESET);

    printf("  Nombre total d'accidents  : " CYAN "%10d\n" RESET,
           tab[indice].nb_accident);

    printf("  Nombre de morts           : " ROUGE "%10d\n" RESET,
           tab[indice].nb_mort);

    printf("  Blesses graves            : " JAUNE "%10d\n" RESET,
           tab[indice].nb_blesses_grave);

    printf("  Blesses legers            : " VERT "%10d\n" RESET,
           tab[indice].nb_blesses_leger);

    printf("  Personnes indemnes        : " CYAN "%10d\n" RESET,
           tab[indice].nb_indemne);

    printf(BLEU "================================================\n" RESET);
    printf("\n");
}


void menu_year(stats_annee tab[MAX]) {
    int annee;
    int choix;
    int continuer = 1;

    while (continuer) {

        printf("\n");
        printf(BLEU "============================================\n" RESET);
        printf(CYAN "          CRASHTECH - YEAR DATA\n" RESET);
        printf(BLEU "============================================\n" RESET);

        printf("\n");
        printf("  1. Consulter les statistiques d'une annee\n");
        printf("  2. Quitter\n");
        printf("\n");

        printf(JAUNE "Votre choix : " RESET);

        if (scanf("%d", &choix) != 1) {
            printf(ROUGE "\nErreur : veuillez entrer un nombre.\n" RESET);
            viderBuffer();
            continue;
        }

        switch (choix) {

            case 1: {
                

                printf("\n");
                printf(CYAN "Entrez une annee entre 2005 et 2024 : " RESET);

                if (scanf("%d", &annee) != 1) {
                    printf(ROUGE "\nErreur : saisie invalide.\n" RESET);
                    viderBuffer();
                    break;
                }

                viderBuffer();

                if (annee >= 2005 && annee <= 2024) {
                    afficher_stats(tab, annee);
                }
                else {
                    printf(ROUGE "\nErreur : annee invalide !\n" RESET);
                    printf("Veuillez choisir une annee entre 2005 et 2024.\n");
                }

                break;
            }

            case 2:
                printf(VERT "\nMerci d'avoir utilise CrashTech !\n" RESET);
                continuer = 0;
                break;

            default:
                printf(ROUGE "\nChoix invalide. Reessayez.\n" RESET);
                break;
        }
    }
}



