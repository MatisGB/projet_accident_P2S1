#include "AgeData.h"


void vider_buffer() { //pour vider le buffer si jamais dans les scanf il y a trop de caractere
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

Chainon *insertChainonCroissant(int age, Chainon *pliste) { // permet de creer et de mettre de maniere croissant les chainon en fonction de l'age
    Chainon *n = creationChainon(age);
    Chainon *p = pliste;

    if (pliste == NULL) {
        return n;
    }

    if (n->age < pliste->age) {
        n->suivant = pliste;
        return n;
    }

    while (p->suivant != NULL && p->suivant->age < n->age) {
        p = p->suivant;
    }

    if (p->suivant != NULL) {
        n->suivant = p->suivant;
        p->suivant = n;
        return pliste;
    } else {
        p->suivant = n;
        return pliste;
    }
}

Chainon *rechercheAge(Chainon *pliste, int age) { // permet de rechercher un age, nous retourne l'emplacement du chainon si il y est ou NULL sinon
    Chainon *n = pliste;
    while (n != NULL) {
        if (age == n->age) {
            return n;
        }
        n = n->suivant;
    }
    return NULL;
}

Stat initialisationStat() { // initialise les différente statistiques 
    Stat s;
    s.pieton.homme = 0;
    s.pieton.femme = 0;
    s.pieton.autre = 0;

    s.conducteur.homme = 0;
    s.conducteur.femme = 0;
    s.conducteur.autre = 0;

    s.passager.homme = 0;
    s.passager.femme = 0;
    s.passager.autre = 0;
    return s;
}

Chainon *creationChainon(int age) { // permet de creer un chainon 
    Stat a = initialisationStat();
    Chainon *n = malloc(sizeof(Chainon));
    if (n == NULL) {
        exit(2);
    }
    n->nmb = a;
    n->age = age;
    n->suivant = NULL;
    return n;
}

int demander_tranche_age() { // demande a l'utilisateur quel tranche d'age il veut consulter
    int tr_age = 0;
    do {
        printf("Quel ecart de tranche d'age voulez-vous consulter ? (donnez un nombre d'annees superieur a 0 et inferieur a 100) : ");
        if (scanf("%d", &tr_age) != 1) { // nous permet de vider le buffer et d'eviter de creer des probleme lors de l'execution
            vider_buffer();
            tr_age = 0;
        } else if (getchar() != '\n') {
            vider_buffer();
            tr_age = 0;
        }
    } while (tr_age <= 0 || tr_age>100);
    return tr_age;
}

char demander_genre() { // demande a l'utilisateur le genre qu'il veut etudier 
    char genre = '0';
    do {
        printf("Pour quel genre voulez-vous voir des donnees ? (homme/femme/autre)\n");
        printf(" - tapez 'H' pour homme\n - tapez 'F' pour femme\n - tapez 'A' pour autre\n");
        if (scanf(" %c", &genre) != 1) {
            vider_buffer();
            genre = '0';
        } else if (getchar() != '\n') {
            vider_buffer();
            genre = '0';
        }
    } while (genre != 'h' && genre != 'H' && genre != 'f' && genre != 'F' && genre != 'a' && genre != 'A');

    return genre;
}

char demander_cat() { // demande à l'utilisateur la categorie qu il veut etudier 
    char cat = '0';
    do {
        printf("Pour quelle categorie de personne voulez-vous voir les donnees ? (conducteur/passager/pieton)\n");
        printf(" - tapez 'C' pour les conducteurs\n - tapez 'P' pour les passagers\n - tapez 'M' pour les pietons/marcheurs\n");
        if (scanf(" %c", &cat) != 1) {
            vider_buffer();
            cat = '0';
        } else if (getchar() != '\n') {
            vider_buffer();
            cat = '0';
        }
    } while (cat != 'C' && cat != 'c' && cat != 'P' && cat != 'p' && cat != 'M' && cat != 'm');

    return cat;
}

char demander_general() { // demande à l'utilisateur si il veut voir les statistique en general 
    char rep = '0';
    do {
        printf("Voulez-vous les statistiques en general (un genre en general ou alors une categorie en general) ? (repondez O pour oui et N pour non)\n");
        printf("Si vous repondez non, vous pourrez choisir un genre et une categorie ensemble (ex: homme-conducteur).\n");
        if (scanf(" %c", &rep) != 1) {
            vider_buffer();
            rep = '0';
        } else if (getchar() != '\n') {
            vider_buffer();
            rep = '0';
        }
    } while (rep != 'O' && rep != 'o' && rep != 'N' && rep != 'n');

    return rep;
}

char demander_choix_general() { //  demande à l'utilisateur si il veut voir les statistique en general sur le genre ou sur la categorie 
    char choix = '0';
    do {
        printf("Voulez-vous les statistiques generales sur le genre ou sur la categorie ? (tapez G pour genre et C pour categorie) : ");
        if (scanf(" %c", &choix) != 1) {
            vider_buffer();
            choix = '0';
        } else if (getchar() != '\n') {
            vider_buffer();
            choix = '0';
        }
    } while (choix != 'G' && choix != 'g' && choix != 'C' && choix != 'c');

    return choix;
}

int calculer_total_fichier(Chainon *p) { // permet d'avoir le nombre total des differentes catgeorie-genre du fichier pour les statistique plus tard 
    int total = 0;
    while (p != NULL) {
        total += p->nmb.conducteur.homme + p->nmb.conducteur.femme + p->nmb.conducteur.autre;
        total += p->nmb.passager.homme   + p->nmb.passager.femme   + p->nmb.passager.autre;
        total += p->nmb.pieton.homme     + p->nmb.pieton.femme     + p->nmb.pieton.autre;
        p = p->suivant;
    }
    return total;
}

int Statistique_age(Chainon *p, char mode, char genre, char cat) {// donne le nombre de personnes d'un age en focntion du choix de l'utilisateur.
    if (p == NULL) {
        return 0;
    }

    if (mode == 'G' || mode == 'g') { // tout les gens d'un genre donne
        if (genre == 'H' || genre == 'h') {
            return p->nmb.conducteur.homme + p->nmb.passager.homme + p->nmb.pieton.homme;
        } else if (genre == 'F' || genre == 'f') {
            return p->nmb.conducteur.femme + p->nmb.passager.femme + p->nmb.pieton.femme;
        } else {
            return p->nmb.conducteur.autre + p->nmb.passager.autre + p->nmb.pieton.autre;
        }
    }

    if (mode == 'C' || mode == 'c') { // tout les gens d'une catgeorie donne
        if (cat == 'C' || cat == 'c') {
            return p->nmb.conducteur.homme + p->nmb.conducteur.femme + p->nmb.conducteur.autre;
        } else if (cat == 'P' || cat == 'p') {
            return p->nmb.passager.homme + p->nmb.passager.femme + p->nmb.passager.autre;
        } else {
            return p->nmb.pieton.homme + p->nmb.pieton.femme + p->nmb.pieton.autre;
        }
    }

    if (genre == 'H' || genre == 'h') {
        if (cat == 'C' || cat == 'c') return p->nmb.conducteur.homme;
        if (cat == 'P' || cat == 'p') return p->nmb.passager.homme;
        return p->nmb.pieton.homme;
    } else if (genre == 'F' || genre == 'f') {
        if (cat == 'C' || cat == 'c') return p->nmb.conducteur.femme;
        if (cat == 'P' || cat == 'p') return p->nmb.passager.femme;
        return p->nmb.pieton.femme;
    } else {
        if (cat == 'C' || cat == 'c') return p->nmb.conducteur.autre;
        if (cat == 'P' || cat == 'p') return p->nmb.passager.autre;
        return p->nmb.pieton.autre;
    }
}

Chainon *initialisation_Liste(Chainon *p, FILE *f) { // initialise la liste de base grace au fichier 
    int a, b, c, d, e, w, g, h, i;
    char ligne[1000];
    Chainon *t;
    while (fscanf(f, "%d;%d;%d;%d;%d;%d;%d;%d;%d", &a, &b, &c, &d, &e, &w, &g, &h, &i) == 9) {
        if (h > 0) { // evite les erreur pour des birth year de 0 
            int age = a - h;
            t = rechercheAge(p, age); 
            if (t == NULL) { // si l'age n'est pas encore dans la liste on cree un chainon qui le contient
                p = insertChainonCroissant(age, p);
                t = rechercheAge(p, age);
            }

            if (e == 1) { // on incremente a chaque fois en fonction de la categorie et genre 
                if (g == 1) {
                    t->nmb.conducteur.homme++;
                } else if (g == 2) {
                    t->nmb.conducteur.femme++;
                } else {
                    t->nmb.conducteur.autre++;
                }
            } else if (e == 2) {
                if (g == 1) {
                    t->nmb.passager.homme++;
                } else if (g == 2) {
                    t->nmb.passager.femme++;
                } else {
                    t->nmb.passager.autre++;
                }
            } else if (e == 3) {
                if (g == 1) {
                    t->nmb.pieton.homme++;
                } else if (g == 2) {
                    t->nmb.pieton.femme++;
                } else {
                    t->nmb.pieton.autre++;
                }
            }
        } else if (h <= 0) {  // si la birth year est a 0 on saute la ligne 
            fgets(ligne, 999, f);
        }
    }
    return p;
}

float Statistique_tranche_age(Chainon *p) { // demande à l'utilisateur ce qu il veut etudier puis calcule les statistiques par tranche d'age du groupe demandé
    if (p == NULL) {
        printf("La liste est vide.\n");
        return 0.0;
    }

    char general = demander_general();
    char mode = 'D'; 
    char genre = '0'; // on initialise avec une valeur aleatoire pour utiliser apres 
    char categorie = '0';

    if (general == 'O' || general == 'o') { // pour savoir si on veut etudier le genre ou general ou la categorie en general
        mode = demander_choix_general();
        if (mode == 'G' || mode == 'g') {
            genre = demander_genre();
        } else {
            categorie = demander_cat();
        }
    } else {
        genre = demander_genre();
        categorie = demander_cat();
    }

    int tr_age = demander_tranche_age();

    int total_fichier = calculer_total_fichier(p);
    if (total_fichier == 0) {
        printf("Aucune donnee exploitable.\n");
        return 0.0;
    }

    char *nom_genre = "";
    if (genre == 'H' || genre == 'h') nom_genre = "hommes";
    else if (genre == 'F' || genre == 'f') nom_genre = "femmes";
    else if (genre == 'A' || genre == 'a') nom_genre = "personnes de genre autre";

    char *nom_cat = "";
    if (categorie == 'C' || categorie == 'c') nom_cat = "conducteurs";
    else if (categorie == 'P' || categorie == 'p') nom_cat = "passagers";
    else if (categorie == 'M' || categorie == 'm') nom_cat = "pietons";

    int stat_globale = 0;
    Chainon *courant = p;

    printf("\n--- Statistiques par tranche d'age (ecart de %d ans) ---\n", tr_age);

    while (courant != NULL) { // permet de faire les statistique sur une unique tranche d age donc on calcul le debut et la fin de la tranche puis on change de chainon etc 
        int debut = (courant->age / tr_age) * tr_age;
        int fin = debut + tr_age - 1;
        int stat_tranche = 0;

        while (courant != NULL && courant->age <= fin) {
            stat_tranche += Statistique_age(courant, mode, genre, categorie);
            courant = courant->suivant;
        }

        float pourcentage = ((float)stat_tranche / total_fichier) * 100.0; // calcul les stat de la tranche 

        if (mode == 'G' || mode == 'g') { // affichage des stats
            printf("Tranche %d - %d ans : parmi toutes les personnes impliquees dans un accident, %.2f%% sont des %s\n",debut, fin, pourcentage, nom_genre);
        } else if (mode == 'C' || mode == 'c') {
            printf("Tranche %d - %d ans : parmi toutes les personnes impliquees dans un accident, %.2f%% sont des %s \n",debut, fin, pourcentage, nom_cat);
        } else{
            printf("Tranche %d - %d ans : parmi toutes les personnes impliquees dans un accident, %.2f%% sont des %s-%s\n",debut, fin, pourcentage, nom_genre, nom_cat);
        }

        stat_globale += stat_tranche;
    }

    float ratio_global = ((float)stat_globale / total_fichier) * 100.0; // donen le ratio global des differente tranche additionné par rapport aux total
    printf("\nTotal sur toutes les tranches : %.2f%% du fichier \n", ratio_global);

    return ratio_global;
}

void libererListe(Chainon *p) { // libere la liste utiliser pour ne pas avoir de fuite de memoire
    Chainon *suivant;
    while (p != NULL) {
        suivant = p->suivant;
        free(p);
        p = suivant;
    }
}


