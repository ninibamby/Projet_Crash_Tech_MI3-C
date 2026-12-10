#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "cvs.h"
#include "age_data.h"
#include "year_data.h"
#include "crash_data.h"


int main(int argc, char *argv[])
{
    FILE *f;

    /* Verification des arguments */
    if (argc != 3)
    {
        printf("Utilisation : ./crashTech <MODE> <fichier.csv>\n");
        printf("Modes disponibles : YEAR_DATA, AGE_DATA, CRASH_DATA\n");
        return 1;
    }

    /* Ouverture du fichier CSV */
    f = fopen(argv[2], "r");

    if (f == NULL)
    {
        printf("Erreur : impossible d'ouvrir le fichier %s\n", argv[2]);
        return 1;
    }


    /* MODE YEAR_DATA */
    if (strcmp(argv[1], "YEAR_DATA") == 0)
    {
        stats_annee tab[maxe];

        initialiser_tableau(tab);

        annee_data(f, tab);

        fclose(f);

        menu_year(tab);
    }


    /* MODE AGE_DATA */
    else if (strcmp(argv[1], "AGE_DATA") == 0)
    {
        liste l;

        initialiserliste(&l);

        age_data(f, &l);

        fclose(f);

        choisir_pyramide(&l);

        liberer_liste(&l);
    }


    /* MODE CRASH_DATA */
    else if (strcmp(argv[1], "CRASH_DATA") == 0)
    {
        noeud *arbre;

        arbre = crash_data(f);

        fclose(f);

        consulterAccident(arbre);

        libererAVL(arbre);
    }


    /* MODE INCONNU */
    else
    {
        printf("Erreur : mode inconnu '%s'\n", argv[1]);
        printf("Modes disponibles : YEAR_DATA, AGE_DATA, CRASH_DATA\n");

        fclose(f);
        return 1;
    }

    return 0;
}