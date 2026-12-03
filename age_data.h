
#include<stdio.h>
#include<stdlib.h>

typedef struct stat_age{                                           //déclaration de la structure stat_age     
int age;
int homme;
int femme;
int genre_inconnu;
int conducteurs;
int passagers;
int pietons;
int type_inconnu;
struct stat_age *suivant;
}stat_age; 



typedef struct liste{                                               //déclaration de la liste contenant les statistiques de chaque age
stat_age *premier;
stat_age *dernier;
}liste;

void ajouter_age(int age, liste *l);
void ajouter_sats(stat_age *a, int genre, int type_usager);
stat_age *creerchainon(int a);
liste initialiserliste(liste l);
int rechercher_age(int age, liste *l);
void ajouter_age(int age, liste *l);
void afficher_pyaramide_par_type(liste *l);
void afficher_pyramide_age_par_genre(liste *l);
void afficher_pyramide_age(liste *l);
void age_data(FILE *f, liste *l);

