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






void afficher_pyramide_age_par_genre(liste *l) {

    if (l == NULL || l->premier == NULL) {
        printf("La liste est vide.\n");
        return;
    }

    stat_age *courant = l->premier;

    int total_homme = 0;
    int total_femme = 0;
    int total_inconnu = 0;
    int max_homme = 0;
    int max_femme = 0;

    // Calcul des totaux et des maximums
    while (courant != NULL) {

        total_homme += courant->homme;
        total_femme += courant->femme;
        total_inconnu += courant->genre_inconnu;

        if (courant->homme > max_homme)
            max_homme = courant->homme;

        if (courant->femme > max_femme)
            max_femme = courant->femme;

        courant = courant->suivant;
    }
    printf("\n");
    printf(CYAN "========== " MAGENTA "PYRAMIDE DES AGES PAR GENRE" CYAN " ===========\n");
    printf("Total femmes : %d | Total hommes : %d\n\n",
           total_femme, total_homme);
 for (int i = 0; i < 44 ; i++)
            printf(" ");
    printf("FEMMES| AGE |HOMMES\n");

    courant = l->premier;

    while (courant != NULL) {

        int nb_etoiles_femme = 0;
        int nb_etoiles_homme = 0;

        if (max_femme > 0)
            nb_etoiles_femme = courant->femme * 50 / max_femme;

        if (max_homme > 0)
            nb_etoiles_homme = courant->homme * 50 / max_homme;

        // Femmes a gauche
        for (int i = 0; i < 50 - nb_etoiles_femme; i++)
            printf(" ");

        for (int i = 0; i < nb_etoiles_femme; i++)
            printf( MAGENTA "*" RESET );

        printf("| %3d | ", courant->age);

        // Hommes a droite
        for (int i = 0; i < nb_etoiles_homme; i++)
            printf( BLEU "*" RESET );

        printf("\n");

        courant = courant->suivant;
    }

    // Genres inconnus
    printf("\n");
    printf(CYAN "================= " MAGENTA "GENRE INCONNU" CYAN " ==================\n");
    printf("Total : %d\n\n", total_inconnu);

    if (total_inconnu == 0) {
        printf("Aucun genre inconnu dans les donnees.\n");
    }
    else {

        courant = l->premier;

        while (courant != NULL) {

            if (courant->genre_inconnu > 0) {

                float pourcentage =
                    courant->genre_inconnu * 100.0 / total_inconnu;

                int nb_etoiles =
                    courant->genre_inconnu * 50 / total_inconnu;

                printf("%3d ans | %6.2f%% | ",
                       courant->age, pourcentage);

                for (int i = 0; i < nb_etoiles; i++)
                    printf("*");

                printf("\n");
            }

            courant = courant->suivant;
        }
    }

    printf("\n===============================================\n");
}






void afficher_pyramide_par_type(liste *l) {

    if (l == NULL || l->premier == NULL) {
        printf("La liste est vide.\n");
        return;
    }

    stat_age *courant = l->premier;

    int total_conducteurs = 0;
    int total_passagers = 0;
    int total_pietons = 0;
    int total_inconnu = 0;

    int max_conducteurs = 0;
    int max_passagers = 0;
    int max_pietons = 0;
    int max_inconnu = 0;

    // Calcul des totaux et maximums
    while (courant != NULL) {

        total_conducteurs += courant->conducteurs;
        total_passagers += courant->passagers;
        total_pietons += courant->pietons;
        total_inconnu += courant->type_inconnu;

        if (courant->conducteurs > max_conducteurs)
            max_conducteurs = courant->conducteurs;

        if (courant->passagers > max_passagers)
            max_passagers = courant->passagers;

        if (courant->pietons > max_pietons)
            max_pietons = courant->pietons;

        if (courant->type_inconnu > max_inconnu)
            max_inconnu = courant->type_inconnu;

        courant = courant->suivant;
    }

    // Conducteurs
    printf("\n");
    printf(CYAN "============ " MAGENTA "PYRAMIDE DES CONDUCTEURS" CYAN " ============\n"); 
    printf("Total : %d\n\n", total_conducteurs);

    courant = l->premier;

    while (courant != NULL) {

        if (courant->conducteurs > 0) {

            int etoiles = courant->conducteurs * 50 / max_conducteurs;

            printf("%3d ans | ", courant->age);

            for (int i = 0; i < etoiles; i++)
                printf("*");

            printf("\n");
        }

        courant = courant->suivant;
    }

   
    printf("\n");
    printf(CYAN "============= " MAGENTA "PYRAMIDE DES PASSAGERS" CYAN " =============\n"); 
    printf("Total : %d\n\n", total_passagers);

    courant = l->premier;

    while (courant != NULL) {

        if (courant->passagers > 0) {

            int etoiles = courant->passagers * 50 / max_passagers;

            printf("%3d ans | ", courant->age);

            for (int i = 0; i < etoiles; i++)
                printf("*");

            printf("\n");
        }

        courant = courant->suivant;
    }

    
    printf("\n");
    printf(CYAN "============== " MAGENTA "PYRAMIDE DES PIETONS" CYAN " ==============\n"); 
    printf("Total : %d\n\n", total_pietons);

    courant = l->premier;

    while (courant != NULL) {

        if (courant->pietons > 0) {

            int etoiles = courant->pietons * 50 / max_pietons;

            printf("%3d ans | ", courant->age);

            for (int i = 0; i < etoiles; i++)
                printf("*");

            printf("\n");
        }

        courant = courant->suivant;
    }

    // Types inconnus
    printf("\n");
    printf(CYAN "========== " MAGENTA "PYRAMIDE DES TYPES INCONNUS" CYAN " ===========\n");     
    printf("Total : %d\n\n", total_inconnu);

    courant = l->premier;

    while (courant != NULL) {

        if (courant->type_inconnu > 0) {

            int etoiles = courant->type_inconnu * 50 / max_inconnu;

            printf("%3d ans | ", courant->age);

            for (int i = 0; i < etoiles; i++)
                printf("*");

            printf("\n");
        }

        courant = courant->suivant;
    }

    printf("\n========================================\n");
}



void afficher_pyramide_age(liste *l) {

    if (l == NULL || l->premier == NULL) {
        printf("La liste est vide.\n");
        return;
    }

    stat_age *courant = l->premier;

    int total = 0;
    int max = 0;

    // Calcul du total et du maximum
    while (courant != NULL) {

        int nombre = courant->homme
                  + courant->femme
                  + courant->genre_inconnu;

        total += nombre;

        if (nombre > max)
            max = nombre;

        courant = courant->suivant;
    }

    if (total == 0) {
        printf("Aucune victime a afficher.\n");
        return;
    }

    printf("\n");
    printf(CYAN "=============== " MAGENTA "PYRAMIDE DES AGES" CYAN " ================\n");         
    printf("Total des victimes : %d\n\n", total);

    courant = l->premier;

    while (courant != NULL) {

        int nombre = courant->homme
                   + courant->femme
                   + courant->genre_inconnu;

        if (nombre > 0) {

            float pourcentage = nombre * 100.0 / total;

            int nb_etoiles = nombre * 50 / max;

            printf("%3d ans | %6.2f%% | ",
                   courant->age, pourcentage);

            for (int i = 0; i < nb_etoiles; i++)
                printf("*");

            printf("\n");
        }

        courant = courant->suivant;
    }

    printf("\n=======================================\n");
}




















void afficher_pyramide_categorie(liste *l, int categorie) {

    if (l == NULL || l->premier == NULL) {
        printf("La liste est vide.\n");
        return;
    }

    stat_age *courant = l->premier;

    int total = 0;
    int max = 0;

    // Premier parcours : calcul du total et du maximum
    while (courant != NULL) {

        int nombre = 0;

        switch (categorie) {

            case 1: nombre = courant->homme; break;
            case 2: nombre = courant->femme; break;
            case 3: nombre = courant->genre_inconnu; break;
            case 4: nombre = courant->conducteurs; break;
            case 5: nombre = courant->passagers; break;
            case 6: nombre = courant->pietons; break;

            default:
                printf("Categorie invalide.\n");
                return;
        }

        total += nombre;

        if (nombre > max)
            max = nombre;

        courant = courant->suivant;
    }

    if (total == 0) {
        printf("Aucune donnee pour cette categorie.\n");
        return;
    }

    // Titre
    switch (categorie) {
        case 1: printf(CYAN "\n============== " MAGENTA "PYRAMIDE DES HOMMES" CYAN " ===============\n"RESET); break;
        case 2: printf(CYAN "\n============== " MAGENTA "PYRAMIDE DES FEMMES" CYAN " ===============\n"RESET); break;
        case 3: printf(CYAN "\n=========== " MAGENTA "PYRAMIDE DU GENRE INCONNU" CYAN " ============\n"RESET); break;
        case 4: printf(CYAN "\n============ " MAGENTA "PYRAMIDE DES CONDUCTEURS" CYAN " ============\n"RESET); break;
        case 5: printf(CYAN "\n============= " MAGENTA "PYRAMIDE DES PASSAGERS" CYAN " =============\n"RESET); break;
        case 6: printf(CYAN "\n============== " MAGENTA "PYRAMIDE DES PIETONS" CYAN " ==============\n"RESET); break;
    }

    printf("Total : %d\n\n", total);

    // Deuxieme parcours : affichage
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

        if (nombre > 0) {

            float pourcentage = nombre * 100.0 / total;

            int nb_etoiles = nombre * 50 / max;

            printf("%3d ans | %6.2f%% | ",
                   courant->age, pourcentage);

            for (int i = 0; i < nb_etoiles; i++)
                printf("*");

            printf("\n");
        }

        courant = courant->suivant;
    }

    printf("\n====================================\n");
}

void choisir_pyramide(liste *l){

        printf(CYAN "\n");
        printf(CYAN "====================================================\n");
        printf(MAGENTA "                    A G E   D A T A\n");
        printf(CYAN "====================================================\n" RESET);

        printf(JAUNE "          Analyse statistique des victimes\n" RESET);
        printf(BLANC "             Repartition par age\n\n" RESET);

  int a, b;
  int continuer = 1;

  while (continuer == 1){

        printf(CYAN "Que souhaitez-vous afficher ?\n" RESET);
        printf(VERT "  1." RESET " Type d'usager\n");
        printf(MAGENTA "  2." RESET " Genre\n");
        printf(JAUNE "  3." RESET " Toutes les statistiques\n");

int valide=0;

do {
 printf(BLANC "\nVotre choix : " RESET);

    if (scanf("%d", &a) != 1) {
        printf("Saisie invalide ! Veuillez recommencer.\n");
        viderBuffer();
    }
    else {
        viderBuffer();
        if (a < 1 || a > 3) {
            printf("Veuillez saisir 1 ou 2.\n");
        }
        else {
            valide = 1;
        }
    }
} while (valide == 0);

    
    if (a==1){
        printf("\n" CYAN "Choisissez un type d'usager :\n" RESET);
        printf(VERT "  1." RESET " Conducteurs\n");
        printf(BLEU "  2." RESET " Passagers\n");
        printf(JAUNE "  3." RESET " Piétons\n");

valide=0;

do{
      printf(BLANC "\nVotre choix : " RESET); 

    if (scanf("%d", &b) != 1) {
        printf("Saisie invalide ! Veuillez recommencer.\n");
        viderBuffer();
    }
    else {
        viderBuffer();
        if (b < 1 || b > 3) {
            printf("Veuillez saisir 1, 2 ou 3.\n");
        }
        else {
            valide = 1;
        }
    }
} while (valide == 0);


    b+=3;
   if(b<7){
   afficher_pyramide_categorie(l, b);
   }
   else if (b==7){
afficher_pyramide_par_type(l);
   }
            }
   else if(a==2){

        printf("\n" CYAN "Choisissez un genre :\n" RESET);
        printf(BLEU "  1." RESET " Hommes\n");
        printf(MAGENTA "  2." RESET " Femmes\n");
        printf(JAUNE "  3." RESET " Genre inconnu\n");
        printf(VERT "  4." RESET " Tous les genres\n");


valide=0;

do{
      printf(BLANC "\nVotre choix : " RESET); 

    if (scanf("%d", &b) != 1) {
        printf("Saisie invalide ! Veuillez recommencer.\n");
        viderBuffer();
    }
    else {
        viderBuffer();
        if (b < 1 || b > 4) {
            printf("Veuillez saisir 1, 2, 3 ou 4.\n");
        }
        else {
            valide = 1;
        }
    }
} while (valide == 0);

        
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
    // Demander si l'utilisateur souhaite continuer

    printf("\n" CYAN "Voulez-vous consulter d'autres donnees ?\n" RESET);
    printf(VERT "  1. Oui\n" RESET);
    printf(ROUGE "  0. Non\n" RESET);
   
valide=0;

do{
      printf(BLANC "\nVotre choix : " RESET); 

    if (scanf("%d", &continuer) != 1) {
        printf("Saisie invalide ! Veuillez recommencer.\n");
        viderBuffer();
    }
    else {
        viderBuffer();
        if (continuer != 0 && continuer != 1) {
        printf("Veuillez saisir 0 ou 1.\n");
        }
        else {
            valide = 1;
        }
    }
} while (valide == 0);


   
}
}



