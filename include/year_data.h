
#ifndef YEAR_DATA_H
#define YEAR_DATA_H

#include <stdio.h>
#include "cvs.h"

#define maxe 20




typedef struct stats_annee {
int nb_accident;
int nb_mort;
int nb_blesses_grave;
int nb_blesses_leger;
int nb_indemne;
} stats_annee;

/* Initialise le tableau des statistiques */
void initialiser_tableau(stats_annee tab[maxe]);

/* Ajoute une personne selon sa gravite */
void ajoutertab(stats_annee *tab, int severity);

/* Recupere et comptabilise les donnees du CSV */
void annee_data(FILE *f, stats_annee tab[maxe]);

/* Affiche les statistiques d’une annee */
void afficher_stats(stats_annee tab[maxe], int annee);

/* Menu de consultation des statistiques */
void menu_year(stats_annee tab[maxe]);

#endif




