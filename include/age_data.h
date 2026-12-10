#ifndef AGE_DATA_H
#define AGE_DATA_H

#include <stdio.h>
#include “cvs.h”

/* fct utile */

void liberer_liste(liste *l);
stat_age *creerchainon(int a);
void initialiserliste(liste *l);
void ajouter_sats(stat_age *a, int genre, int type_usager);
void ajouter_age(int age, liste *l);
int rechercher_age(int age, liste *l);

/* la fct */

void age_data(FILE *f, liste *l);

/* affichage */

void afficher_pyramide_age(liste *l);
void afficher_pyramide_age_par_genre(liste *l);
void afficher_pyramide_par_type(liste *l);
void afficher_pyramide_categorie(liste *l, int categorie);

void choisir_pyramide(void);
void viderBuffer(void);

#endif