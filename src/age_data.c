#include<stdio.h>
#include<stdlib.h>
#include"cvs.h"
#include"age_data.h"

 void liberer_liste(liste *l) {
if (l == NULL) {
        return;
}
 stat_age *courant = l->premier;
 while (courant != NULL) {
        stat_age *temp = courant;
        courant = courant->suivant;
        free(temp);
    }
    l->premier = NULL;
    l->dernier = NULL;
 } 
  
stat_age *creerchainon(int a){                                      // fonction permettant de creer un chainon contenant un age 

stat_age *nouveau = malloc(sizeof(stat_age));                     
if(nouveau == NULL){
printf("erreur");
  exit(1);
}

nouveau->age = a;
nouveau->homme = 0;     
nouveau->type_inconnu = 0;                                            //initialisation des champs a 0
nouveau->femme = 0;
nouveau->genre_inconnu = 0;
nouveau->conducteurs = 0;
nouveau->passagers = 0;
nouveau->pietons = 0;
nouveau->suivant = NULL;  
return nouveau;
}

void initialiserliste(liste *l){                                   // fonction permettant d'initialiser une liste
if(l==NULL){
  return ;
}
  l->premier = NULL;
l->dernier = NULL;

}

void ajouter_sats(stat_age *a, int genre, int type_usager){         //procédure permettant d'incrémenter des statistiques à un chainon contenant un age
if(a==NULL){
return;
}
switch(genre){

  case 1 :
    a->homme++;
  break;

  case 2 :
    a->femme++;
  break;
  
  default : 
   a->genre_inconnu++;;
  break;
}

switch(type_usager){

  case 1 :
    a->conducteurs++;
  break;

  case 2 :
    a->passagers++;
  break;
  
  case 3 :
    a->pietons++;
  break;

  default : 
    a->type_inconnu++;
  break;
}
}


void ajouter_age(int age, liste *l){                                //procédure permettant d'ajouter un age a la liste triée dans l'ordre croissant
    if (l == NULL) {
        return;
    }

    stat_age *courant = l->premier;
    stat_age *precedent = NULL;

    while (courant != NULL && courant->age < age) {
        precedent = courant;
        courant = courant->suivant;
    }
    
  
  if (courant != NULL && courant->age == age) {
        return;
    }

  stat_age *nouveau = creerchainon(age);
  if (nouveau == NULL) {
    return;
}
 if (precedent == NULL) {
        nouveau->suivant = l->premier;
        l->premier = nouveau;
    }
else {
  nouveau->suivant = courant;
  precedent->suivant = nouveau;
    }
if (nouveau->suivant == NULL) {
        l->dernier = nouveau;
    }
}


int rechercher_age(int age, liste *l){                            // fonction permettant de retourner l'emplacement d'un age dans la liste
if (l == NULL){
return -1;
}
int n = 0;
stat_age *courant = l->premier;
while(courant!=NULL){
if(courant->age == age){
return n;
}
courant = courant->suivant;
n++;
}
return -1;
}


void age_data(FILE *f, liste *l) {

    if (f == NULL || l == NULL) {
        return;
    }

    CsvData *data;

    while ((data = recup_data(f)) != NULL) {

        if (data->birth_year >= 0 && data->birth_year <= 120) {
        
          if (rechercher_age(data->birth_year, l) == -1) {
              ajouter_age(data->birth_year, l);
            }

            stat_age *courant = l->premier;
        
            while (courant != NULL && courant->age != data->birth_year) {
                courant = courant->suivant;
            }
            if (courant != NULL) {
                ajouter_sats(courant, data->gender, data->user_type);
            }
        }

        free(data);
    }
close_csv(f);
  }






void afficher_pyramide_age(liste *l) {                                 //procédure permettant d'afficher la pyramide des ages

    if (l == NULL || l->premier == NULL) {
        printf("La liste est vide.\n");
        return;
    }

    stat_age *courant = l->premier;

    int total = 0;


    while (courant != NULL) {

        total += courant->homme;
        total += courant->femme;
        total += courant->genre_inconnu;

        courant = courant->suivant;                                   //nombres de personnes totales
    }

    if (total == 0) {
        printf("Aucune victime a afficher.\n");
        return;
    }

    
    courant = l->premier;

    printf("\n========== PYRAMIDE DES AGES ==========\n");
    printf("Total des victimes : %d\n\n", total);

    while (courant != NULL) {

        int nombre = courant->homme
                   + courant->femme
                   + courant->genre_inconnu;

        float pourcentage = (nombre * 100.0) / total;                        //calcul du pourncentage de personnes par age

        // Affichage de l'age et du pourcentage
        printf("%3d ans | %6.2f%% | ", courant->age, pourcentage);

        // Barre graphique
        int i;
        int nb_etoiles = (int)(pourcentage * 2);

        for (i = 0; i < nb_etoiles; i++) {
            printf("*");
        }

        printf("\n");

        courant = courant->suivant;
    }

    printf("\n=======================================\n");
}



void afficher_pyramide_age_par_genre(liste *l) {                             //procédure permettant d'afficher la pyramide des ages par genre



    if (l == NULL || l->premier == NULL) {
        printf("La liste est vide.\n");
        return;
    }

    stat_age *courant;
    int total_homme = 0;
    int total_femme = 0;
    int total_inconnu = 0;

    // Calcul des totaux pour chaque genre
    courant = l->premier;

    while (courant != NULL) {
        total_homme += courant->homme;
        total_femme += courant->femme;
        total_inconnu += courant->genre_inconnu;

        courant = courant->suivant;
    }

    // PYRAMIDE DES HOMMES
  printf("\n========== PYRAMIDE DES HOMMES ==========\n");
    printf("Total de victimes hommes : %d\n\n", total_homme);

    if (total_homme == 0) {
        printf("Aucun homme dans les donnees.\n");
    }
    else {
        courant = l->premier;

        while (courant != NULL) {
if (courant->homme > 0){
            float pourcentage =
                courant->homme * 100.0 / total_homme;

            printf("%3d ans | %6.2f%% | ",
                   courant->age, pourcentage);

            int nb_etoiles = (int)(pourcentage * 2);

            for (int i = 0; i < nb_etoiles; i++) {
                printf("*");
            }

            printf("\n");
}
            courant = courant->suivant;
        }
    }

    // PYRAMIDE DES FEMMES
   printf("\n========== PYRAMIDE DES FEMMES ==========\n");
    printf("Total de victimes femmes : %d\n\n", total_femme);

    if (total_femme == 0) {
        printf("Aucune femme dans les donnees.\n");
    }
    else {
        courant = l->premier;

        while (courant != NULL) {
if (courant->femme > 0){
            float pourcentage =
                courant->femme * 100.0 / total_femme;

            printf("%3d ans | %6.2f%% | ",
                   courant->age, pourcentage);

            int nb_etoiles = (int)(pourcentage * 2);

            for (int i = 0; i < nb_etoiles; i++) {
                printf("*");
            }

            printf("\n");
}
            courant = courant->suivant;
        }
    }

    // PYRAMIDE DU GENRE INCONNU
  printf("\n========== PYRAMIDE GENRE INCONNU ==========\n");
    printf("Total de victimes de genre inconnu : %d\n\n", total_inconnu);

    if (total_inconnu == 0) {
        printf("Aucun genre inconnu dans les donnees.\n");
    }
    else {
        courant = l->premier;

        while (courant != NULL) {
if (courant->genre_inconnu > 0){
            float pourcentage =
                courant->genre_inconnu * 100.0 / total_inconnu;

            printf("%3d ans | %6.2f%% | ",
                   courant->age, pourcentage);

            int nb_etoiles = (int)(pourcentage * 2);

            for (int i = 0; i < nb_etoiles; i++) {
                printf("*");
            }

            printf("\n");
}
            courant = courant->suivant;
        }
    }

    printf("\n========================================\n");
}






void afficher_pyramide_par_type(liste *l){                                   //procédure permettant d'afficher la pyramide des ages par type d'usagers
 if (l == NULL || l->premier == NULL) {
        printf("La liste est vide.\n");
        return;
    }

    stat_age *courant;

    int total_conducteurs = 0;
    int total_passagers = 0;
    int total_pietons = 0;
    int total_inconnu = 0;

    // Calcul des totaux pour chaque type
    courant = l->premier;

    while (courant != NULL) {

        total_conducteurs += courant->conducteurs;
        total_passagers += courant->passagers;
        total_pietons += courant->pietons;
        total_inconnu += courant->type_inconnu;

        courant = courant->suivant;
    }

    // PYRAMIDE DES CONDUCTEURS
printf("\n========== PYRAMIDE DES CONDUCTEURS ==========\n");
    printf("Total de victimes conducteurs : %d\n\n", total_conducteurs);

    if (total_conducteurs == 0) {
        printf("Aucun conducteur dans les donnees.\n");
    }
    else {
        courant = l->premier;

        while (courant != NULL) {
if (courant->conducteurs > 0){
            float pourcentage = courant->conducteurs * 100.0 / total_conducteurs;

            printf("%3d ans | %6.2f%% | ",
                   courant->age, pourcentage);

            int nb_etoiles = (int)(pourcentage * 2);

            for (int i = 0; i < nb_etoiles; i++) {
                printf("*");
            }

            printf("\n");
}
            courant = courant->suivant;
        
}
}

    // PYRAMIDE DES PASSAGERS
printf("\n========== PYRAMIDE DES PASSAGERS ==========\n");
    printf("Total de victimes passagers : %d\n\n", total_passagers);

    if (total_passagers == 0) {
        printf("Aucun passager dans les donnees.\n");
    }
    else {
        courant = l->premier;

        while (courant != NULL) {
if(courant->passagers > 0){
            float pourcentage =
                courant->passagers * 100.0 / total_passagers;

            printf("%3d ans | %6.2f%% | ",
                   courant->age, pourcentage);

            int nb_etoiles = (int)(pourcentage * 2);

            for (int i = 0; i < nb_etoiles; i++) {
                printf("*");
            }

            printf("\n");
}
            courant = courant->suivant;
        }
    }

    // PYRAMIDE DES PIETONS
printf("\n========== PYRAMIDE DES PIETONS ==========\n");
    printf("Total de victimes pietons : %d\n\n", total_pietons);

    if (total_pietons == 0) {
        printf("Aucun pieton dans les donnees.\n");
    }
    else {
        courant = l->premier;

        while (courant != NULL) {
if (courant->pietons > 0){
            
  float pourcentage = courant->pietons * 100.0 / total_pietons;

            printf("%3d ans | %6.2f%% | ",
                   courant->age, pourcentage);

            int nb_etoiles = (int)(pourcentage * 2);

            for (int i = 0; i < nb_etoiles; i++) {
                printf("*");
            }

            printf("\n");
}
            courant = courant->suivant;
        }
    }

    // PYRAMIDE DES TYPES INCONNUS
printf("\n========== PYRAMIDE DES TYPES INCONNUS ==========\n");
    printf("Total de victimes de types inconnus : %d\n\n", total_inconnu);

    if (total_inconnu == 0) {
        printf("Aucun type inconnu dans les donnees.\n");
    }
    else {
        courant = l->premier;

        while (courant != NULL) {
if (courant->type_inconnu > 0){
            float pourcentage =
                courant->type_inconnu * 100.0 / total_inconnu;

            printf("%3d ans | %6.2f%% | ",
                   courant->age, pourcentage);

            int nb_etoiles = (int)(pourcentage * 2);

            for (int i = 0; i < nb_etoiles; i++) {
                printf("*");
            }

            printf("\n");
}
            courant = courant->suivant;
        }
    }

    printf("\n========================================\n");
}


void afficher_pyramide_categorie(liste *l, int categorie) {

    if (categorie < 1 || categorie > 6) {
    printf("Categorie invalide.\n");
    return ;
    }

    if (l == NULL || l->premier == NULL) {
        printf("La liste est vide.\n");
        return;
    }

    stat_age *courant = l->premier;

    int total = 0;

    // Calcul du total de la categorie
    while (courant != NULL) {

        switch (categorie) {

            case 1:
                total += courant->homme;
                break;

            case 2:
                total += courant->femme;
                break;

            case 3:
                total += courant->genre_inconnu;
                break;

            case 4:
                total += courant->conducteurs;
                break;

            case 5:
                total += courant->passagers;
                break;

            case 6:
                total += courant->pietons;
                break;
        }

        courant = courant->suivant;
    }

    if (total == 0) {
        printf("Aucune donnee pour cette categorie.\n");
        return;
    }

    // Affichage du titre
    switch (categorie) {

        case 1: printf("\n========== PYRAMIDE DES HOMMES ==========\n"); break;
        case 2: printf("\n========== PYRAMIDE DES FEMMES ==========\n"); break;
        case 3: printf("\n========== PYRAMIDE DES GENRES INCONNUS ==========\n"); break;
        case 4: printf("\n========== PYRAMIDE DES CONDUCTEURS ==========\n"); break;
        case 5: printf("\n========== PYRAMIDE DES PASSAGERS ==========\n"); break;
        case 6: printf("\n========== PYRAMIDE DES PIETONS ==========\n"); break;
    }

    printf("Total : %d\n\n", total);

    courant = l->premier;

    while (courant != NULL) {

        int nombre = 0;

        switch (categorie) {

            case 1: nombre = courant->homme; break;
            case 2: nombre = courant->femme; break;
            case 3: nombre = courant->genre_inconnu; break;
            case 4: nombre = courant->conducteurs; break;
            case 5: nombre = courant->passagers; break;
            case 6: nombre = courant->pietons; break;
        }
if (nombre>0){
        float pourcentage = nombre * 100.0 / total;

        printf("%3d ans | %6.2f%% | ",
               courant->age, pourcentage);

        int nb_etoiles = (int)(pourcentage * 2);

        for (int i = 0; i < nb_etoiles; i++) {
            printf("*");
        }

        printf("\n");
}
        courant = courant->suivant;
    }

    printf("\n====================================\n");
}

void choisir_pyramide(liste *l){
  int a=0;
  int b=0;
printf("voulez vous afficher par : 1.type 2.genre 3.tout\n");

do {
    if (scanf("%d", &a) != 1) {
        printf("Mauvaise entree, recommencez.\n");
        viderBuffer();
        a = 0;
        continue;
    }

    viderBuffer();

    if (a < 1 || a > 3) {
        printf("Mauvaise entree, recommencez.\n");
    }
} while (a < 1 || a > 3);




if (a==1){ printf("voulez vous 1.conducteurs 2.passagers 3.piétons 4.tous les types\n");
    
    
    do {
    if (scanf("%d", &b) != 1) {
        printf("Mauvaise entree, recommencez.\n");
        viderBuffer();
        b = 0;
        continue;
    }

    viderBuffer();

    if (b < 1 || b > 4) {
        printf("Mauvaise entree, recommencez.\n");
    }
} while (b < 1 || b > 4);


    b+=3;
   if(b<7){
   afficher_pyramide_categorie(l, b);
   }
   else if (b==7){
afficher_pyramide_par_type(l);
   }
             }
   else if(a==2){
  printf("voulez vous 1.hommes 2. femmes 3.genre_inconnu 4.Tous les genres \n");
  
    do {
    if (scanf("%d", &b) != 1) {
        printf("Mauvaise entree, recommencez.\n");
        viderBuffer();
        b = 0;
        continue;
    }

    viderBuffer();

    if (b < 1 || b > 4) {
        printf("Mauvaise entree, recommencez.\n");
    }
} while (b < 1 || b > 4);

    if(b<4){
   afficher_pyramide_categorie(l, b);
   }
   else if (b==4){
afficher_pyramide_age_par_genre(l);
   }
   }

    // Affichage des statistiques
   else{
    afficher_pyramide_age(l);
}
}
