#ifndef AGE_DATA_H
#define AGE_DATA_H

#include <stdio.h>
#include "cvs.h"


// Structure d'un maillon contenant les statistiques d'un âge

typedef struct stat_age {
    int age;
    int homme;
    int femme;
    int genre_inconnu;
    int conducteurs;
    int passagers;
    int pietons;
    int type_inconnu;
    struct stat_age *suivant;
} stat_age;

// Structure de la liste chaînée

typedef struct liste {
    stat_age *premier;
    stat_age *dernier;
} liste;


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

void choisir_pyramide(liste*l);
void viderBuffer();

#endif