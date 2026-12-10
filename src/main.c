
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