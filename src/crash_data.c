#include "crash_data.h"
#include "cvs.h"


victime *creevictime() {
    victime *a = malloc(sizeof(victime));
    if (a == NULL){
        exit(EXIT_FAILURE);
    }
    a->age = 0;
    a->genre = 0;
    a->gravite = 0;
    a->type = 0;
    a->suivant = NULL;
    return a;
}

voiture *creevoiture() {

    voiture *v = malloc(sizeof(voiture));

    if (v == NULL){
        exit(EXIT_FAILURE);
    }
    v->id = NULL;
    v->purpose = 0;
    v->victimes = NULL;
    v->suivant = NULL;
    return v;

}

noeud *creenoeud(char *cle) {

    noeud *n = malloc(sizeof(noeud));

    if (n == NULL){
        exit(EXIT_FAILURE);
    }
    n->cle = malloc(strlen(cle) + 1);

    if (n->cle == NULL){
        exit(EXIT_FAILURE);
    }
    strcpy(n->cle, cle);
    n->voitures = NULL;
    n->equilibre = 0;
    n->gauche = NULL;
    n->droite = NULL;
    return n;

}

int MIN(int a,int b){
    if (a<b){
        return a;
    }
    return b;
}

int MAX(int a,int b){
    if (a>b){
        return a;
    }
    return b;
}


voiture *rechercheVoiture(voiture *v, char *id) {
    if (id == NULL){
    return NULL;
    }
    while (v != NULL) {
    if (v->id != NULL && strcmp(v->id, id) == 0) {
    return v;
    }
        v = v->suivant;
    }
    return NULL;
}

int hauteur(noeud* a){
    if (a==NULL){
        return 0;
    }
    return 1+ MAX(hauteur(a->gauche), hauteur(a->droite));
}

noeud *rechercheAVL(noeud *a, char *cle) {

    if (a == NULL) {
        return NULL;
    }

    int comparaison = strcmp(cle, a->cle);

    if (comparaison == 0) {
        return a;
    }

    if (comparaison < 0) {
        return rechercheAVL(a->gauche, cle);
    }

    return rechercheAVL(a->droite, cle);

}

noeud *rotationDroite(noeud *a) {
    if (a == NULL || a->gauche == NULL){
        return a;
    }
    noeud *pivot = a->gauche;

    a->gauche = pivot->droite;
    pivot->droite = a;
int eq_a=a->equilibre;
int eq_p=pivot->equilibre;

eq_a = eq_a - MIN(eq_p, 0) + 1;
eq_p = MAX(eq_a + 2, MAX(eq_a + eq_p + 2, eq_p + 1));

    a->equilibre=eq_a;
    pivot->equilibre=eq_p;

    return pivot;
}

noeud *rotationGauche(noeud *a) {
    if (a == NULL || a->droite == NULL)
        return a;

    noeud *pivot = a->droite;

    a->droite = pivot->gauche;
    pivot->gauche = a;
int eq_a=a->equilibre;
int eq_p=pivot->equilibre;

eq_a = eq_a - MAX(eq_p, 0) - 1;
eq_p = MIN(eq_a - 2, MIN(eq_a + eq_p - 2, eq_p - 1));

    a->equilibre=eq_a;
    pivot->equilibre=eq_p;

    return pivot;
}

noeud *doubleRotationDroite(noeud *a) {
    if (a == NULL)
        return NULL;

    a->gauche = rotationGauche(a->gauche);

    return rotationDroite(a);
}

noeud *doubleRotationGauche(noeud *a) {
    if (a == NULL)
        return NULL;

    a->droite = rotationDroite(a->droite);

    return rotationGauche(a);
}


noeud *equilibrageAVL(noeud *a) {
    if (a == NULL)
        return NULL;

    if (a->equilibre >= 2 && a->droite != NULL){
        if( a->droite->equilibre >= 0){
            return rotationGauche(a);
        }
        else{
            return doubleRotationGauche(a);
        }
    }

    if (a->equilibre <= -2 && a->gauche !=NULL) {
        if (a->gauche->equilibre <= 0)
            return rotationDroite(a);
        else
            return doubleRotationDroite(a);
    }

    return a;
}

void libererVoitures(voiture *v) {

    voiture *tmp;

    while (v != NULL) {
        tmp = v;
        v = v->suivant;
        libererVictimes(tmp->victimes);
        free(tmp->id);
        free(tmp);
    }
}

void libererVictimes(victime *v) {
    victime *tmp;

    while (v != NULL) {
        tmp = v;
        v = v->suivant;
        free(tmp);
    }
}

void libererAVL(noeud *a) {
    if (a == NULL){
        return;
}
    libererAVL(a->gauche);
    libererAVL(a->droite);
    libererVoitures(a->voitures);
    free(a->cle);
    free(a);
}

noeud *rechercheOuCree(noeud *a, voiture v) {       //rechrche si le noeud existe deja sinon en cree un nouveau 
    noeud *n = rechercheAVL(a, v.id);

    if (n != NULL)
        return n;

    return creenoeud(v.id);
}


noeud *insertionAVL(noeud *a, char *cle, voiture *v, int *h) {

    if (a == NULL) {
        *h = 1;
        a = creenoeud(cle);
        a->voitures = v;
        return a;
    }

    int comparaison = strcmp(cle, a->cle);

    if (comparaison < 0) {
        a->gauche = insertionAVL(a->gauche, cle, v, h);
        *h = -*h;
    }
    else if (comparaison > 0) {
        a->droite = insertionAVL(a->droite, cle, v, h);
    }
    else {
        *h = 0;
        return a;
    }

    if (*h != 0) {

        a->equilibre = a->equilibre + *h;

        a = equilibrageAVL(a);

        if (a->equilibre == 0) {
            *h = 0;
        }
        else {
            *h = 1;
        }
    }

    return a;
}

noeud *crash_data(FILE *f) {
    CsvData *data;
    noeud *arbre = NULL;
    noeud *n;
    voiture *v;
    victime *vic;
    char cle[40];

    while ((data = recup_data(f)) != NULL) {// recupere toute les lignes du fichier une par une 

        sprintf(cle, "%d%s", data->year, data->collision_id); // cree la cle anee+id accident 
        n = rechercheAVL(arbre, cle);       //regarde si le noeud existe 
        v = NULL;
        if (n != NULL){
            v = rechercheVoiture(n->voitures, data->vehicle_id); 
        }
        vic = creevictime();

        vic->age = data->year - data->birth_year;
        vic->genre = data->gender;
        vic->gravite = data->severity;
        vic->type = data->user_type;

        if (n == NULL) {

            v = creevoiture();

            v->id = malloc(strlen(data->vehicle_id) + 1);

            if (v->id == NULL){
                exit(EXIT_FAILURE);
            }
            strcpy(v->id, data->vehicle_id);

            v->purpose = data->purpose;
            v->victimes = vic;
            
            int h=0;

            arbre = insertionAVL(arbre, cle, v,&h);
        }

        else if (v == NULL) {

            v = creevoiture();
            v->id = malloc(strlen(data->vehicle_id) + 1);

            if (v->id == NULL){
                exit(EXIT_FAILURE);
            }
            strcpy(v->id, data->vehicle_id);

            v->purpose = data->purpose;
            v->victimes = vic;

            v->suivant = n->voitures;
            n->voitures = v;
        }
        else {
            vic->suivant = v->victimes;
            v->victimes = vic;
        }
        free(data);
    }
    close_csv(f);
    return arbre;
}

int lireChiffres(char *message, char *chaine, int taille, int max){

    printf("%s", message);

    if (fgets(chaine, taille, stdin) == NULL)

        return 0;

    /* Verifier si la saisie est trop longue */

    if (strchr(chaine, '\n') == NULL){
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
        printf("saisie trop longue \n");
        return 0;
    }

    chaine[strcspn(chaine, "\n")] = '\0';   //supp le retour a la ligne 

    int longueur = strlen(chaine);

    if (longueur == 0 ){        //verifie si saisie vide 
        printf("vous devez saisir une valeur \n");
        return 0;
    }
    if (longueur > max){
        printf("nombre de chiffre trop imporantant \n");
        return 0;
    }
    /* verif qu'il n'y a que des chiffres */
    for (int i = 0; i < longueur; i++) {

        if (chaine[i] < '0' || chaine[i] > '9'){
            printf("veuillez ne saisir que des chiffres \n");
            return 0;
        }
    }

    return 1;

}

char *texteGenre(int genre) {
    switch (genre) {
        case 1: return "Masculin";
        case 2: return "Feminin";
        default: return "Non renseigne";
    }
}

char *texteGravite(int gravite) {
    switch (gravite) {
        case 1: return "Indemne";
        case 2: return "Tue";
        case 3: return "Blesse grave";
        case 4: return "Blesse leger";
        default: return "Inconnue";
    }
}

char *texteTypeUsager(int type) {
    switch (type) {
        case 1: return "Conducteur";
        case 2: return "Passager";
        case 3: return "Pieton";
        default: return "Inconnu";
    }
}

char *textePurpose(int purpose) {
    switch (purpose) {
        case -1:
        case 0: return "Non renseigne";
        case 1: return "Domicile - travail";
        case 2: return "Domicile - ecole";
        case 3: return "Courses";
        case 4: return "Deplacement professionnel";
        case 5: return "Loisirs";
        default:
            if (purpose >= 6) return "Autres";
            return "Inconnu";
    }
}

void afficherAccident(noeud *a){

    if (a == NULL) {
        printf("\nAccident introuvable.\n");
        return;
    }
    printf("\n");
    printf("============================================\n");
    printf("             FICHE ACCIDENT\n");
    printf("============================================\n");
    printf("Identifiant : %s\n", a->cle);
    voiture *v = a->voitures;
    int numero_voiture = 1;

    while (v != NULL) {
        printf("\n--------------------------------------------\n");
        printf(" VEHICULE %d\n", numero_voiture);
        printf("--------------------------------------------\n");
        printf("clée accident : %s\n", v->id);
        printf("Utilisation : %s\n", textePurpose(v->purpose));
        victime *vic = v->victimes;
        int numero_victime = 1;

        while (vic != NULL) {
            printf("\n  Victime %d\n", numero_victime);
            printf("  Age        : %d ans\n", vic->age);
            printf("  Genre      : %s\n", texteGenre(vic->genre));
            printf("  Gravite    : %s\n", texteGravite(vic->gravite));
            printf("  Usager     : %s\n", texteTypeUsager(vic->type));
            vic = vic->suivant;
            numero_victime++;
        }
        v = v->suivant;
        numero_voiture++;
    }
    printf("\n============================================\n");
}


void consulterAccident(noeud *arbre){

    char annee[6];
    char crash_id[10];
    char cle[13];

    printf("\n===== CONSULTER UN ACCIDENT =====\n");

    if (arbre == NULL){
        printf("Aucun accident dans la base.\n");
        return;
    }
    int continuer = 1; 

    while(continuer == 1){

    int valide =0;

    while(valide==0){

            if (lireChiffres("Annee : ", annee, sizeof(annee), 4) == 1){
                if (strlen(annee) == 4){
                    valide = 1;
                }
                else{
                   printf("L'annee doit contenir 4 chiffres.\n");
                }
            }
        }

        // Demander le Crash ID

        valide = 0;

        while (valide == 0){
            if (lireChiffres("Crash ID : ", crash_id, sizeof(crash_id), 8) == 1){
                valide = 1;
            }
        }

        // Construire la cle

        int longueur = strlen(crash_id);

        strcpy(cle, annee);

        for (int i = 0; i < 8 - longueur; i++){
            strcat(cle, "0");
        }

        strcat(cle, crash_id);

        printf("Cle recherchee : %s\n", cle);

        // Rechercher dans l'AVL

        noeud *accident = rechercheAVL(arbre, cle);
        if (accident == NULL){
            printf("Aucun accident trouve.\n");
        }
        else{
            printf("Accident trouve !\n");
            afficherAccident(accident);
        }

        // Demander si on continue

        int choix;

        do {

            printf("\nVoulez-vous consulter un autre accident ?\n");

            printf("1. Oui\n");

            printf("2. Non\n");

            printf("Votre choix : ");

            if ( scanf("%d", &choix) != 1){
         		printf("Veuillez saisir un nombre.\n");
        		viderBuffer();
        		choix=0;
        		continue;
	        }
	
	        viderBuffer();
            if (choix != 1 && choix != 2) {

                printf("Veuillez saisir 1 ou 2.\n");
            }

        } while (choix != 1 && choix != 2);

    if (choix == 1) {

    continuer = 1;

    }

    else {

    continuer = 0;
        }
    }
}


 

