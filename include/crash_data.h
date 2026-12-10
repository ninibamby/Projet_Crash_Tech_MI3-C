#ifndef CRASH_DATA_H
#define CRASH_DATA_H

#include <stdio.h>
#include "cvs.h"

typedef struct victime {
int age;
int genre;
int gravite;
int type;
struct victime *suivant;
} victime;

typedef struct voiture {
char *id;
int purpose;
victime *victimes;
struct voiture *suivant;
} voiture;

typedef struct noeud {
char *cle;
voiture *voitures;
int equilibre;
struct noeud *gauche;
struct noeud *droite;
} noeud;

int MIN(int a,int b);
int MAX(int a,int b);

/* Création */
victime *creevictime(void);
voiture *creevoiture(void);
noeud *creenoeud(char *cle);

/* Recherche */
voiture *rechercheVoiture(voiture *v, char *id);
noeud *rechercheAVL(noeud *a, char *cle);
noeud *rechercheOuCree(noeud *a, voiture v);

/* AVL */
int hauteur(noeud *a);
noeud *rotationDroite(noeud *a);
noeud *rotationGauche(noeud *a);
noeud *doubleRotationDroite(noeud *a);
noeud *doubleRotationGauche(noeud *a);
noeud *equilibrageAVL(noeud *a);
noeud *insertionAVL(noeud *a, char *cle, voiture *v,int *h);

/* Libération mémoire */
void libererVoitures(voiture *v);
void libererVictimes(victime *v);
void libererAVL(noeud *a);

/* Données des accidents */
noeud *crash_data(FILE *f);

/* Saisie et affichage */
int lireChiffres(char *message, char *chaine, int taille, int max);

char *texteGenre(int genre);
char *texteGravite(int gravite);
char *texteTypeUsager(int type);
char *textePurpose(int purpose);

void afficherAccident(noeud *a);
void consulterAccident(noeud *arbre);

#endif