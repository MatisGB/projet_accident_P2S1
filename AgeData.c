#include "AgeData.h"

Chainon *insertChainonCroissant(int age, Chainon *pliste) {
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

Chainon *rechercheAge(Chainon *pliste, int age) {
    Chainon *n = pliste;
    while (n != NULL) {
        if (age == n->age) {
            return n;
        }
        n = n->suivant;
    }
    return NULL;
}

Stat initialisationStat() {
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

Chainon *creationChainon(int age) {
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

int demander_tranche_age() {
    int tr_age = 0;
    do {
        printf("Quel ecart de tranche d'age voulez-vous consulter ? (donnez un nombre > 0) : ");
        if (scanf("%d", &tr_age) != 1) { // scanf("%d", &tr_age) != 1 veut pas dire que l'utilisateur a rentre quelque chose different de 1 juste le scanf renvoie 1 si c'est un int et 0 sinon,donc si ca renvoi 0 on rentre dans le if.
            // petit probleme quand je mettais des caractere donc IA m'a dit de mettre ce getchar
            while (getchar() != '\n');// permet si caractere rentré de les degager du buffer si je capte bien
            tr_age = 0; 
        }
    } while (tr_age <= 0);
    return tr_age;
}

char demander_genre() {
    char genre;
    do {
        printf("Pour quel genre voulez-vous voir des donnees ? (homme/femme/autre)\n");
        printf(" - tapez 'H' pour homme\n - tapez 'F' pour femme\n - tapez 'A' pour autre\n");
        scanf(" %c", &genre);
    } while (genre != 'h' && genre != 'H' && genre != 'f' && genre != 'F' && genre != 'a' && genre != 'A');

    return genre;
}

char demander_cat() {
    char cat;
    do {
        printf("Pour quelle categorie de personne voulez-vous voir les donnees ? (conducteur/passager/pieton)\n");
        printf(" - tapez 'C' pour les conducteurs\n - tapez 'P' pour les passagers\n - tapez 'M' pour les pietons/marcheurs\n");
        scanf(" %c", &cat);
    } while (cat != 'C' && cat != 'c' && cat != 'P' && cat != 'p' && cat != 'M' && cat != 'm');

    return cat;
}

char demander_general(char genre) {
    char rep;
    do {
        if (genre == 'H' || genre == 'h') {
            printf("Voulez-vous les statistiques sur les hommes en general ? (O pour oui, N pour non)\n");
            printf("Si vous repondez non, vous pourrez choisir une categorie parmi les hommes.\n");
        } else if (genre == 'F' || genre == 'f') {
            printf("Voulez-vous les statistiques sur les femmes en general ? (O pour oui, N pour non)\n");
            printf("Si vous repondez non, vous pourrez choisir une categorie parmi les femmes.\n");
        } else {
            printf("Voulez-vous les statistiques sur les personnes dont on ne connait pas le genre en general ? (O pour oui, N pour non)\n");
            printf("Si vous repondez non, vous pourrez choisir une categorie parmi ces personnes.\n");
        }
        scanf(" %c", &rep);
    } while (rep != 'O' && rep != 'o' && rep != 'N' && rep != 'n');

    return rep;
}

int Statistique_age(Chainon *p, int *total, char genre, char rep, char cat) {
    if (p == NULL) {
        *total = 0;
        return 0;
    }

    int tot_homme = p->nmb.conducteur.homme + p->nmb.passager.homme + p->nmb.pieton.homme;
    int tot_femme = p->nmb.conducteur.femme + p->nmb.passager.femme + p->nmb.pieton.femme;
    int tot_autre = p->nmb.conducteur.autre + p->nmb.passager.autre + p->nmb.pieton.autre;

    *total = tot_autre + tot_femme + tot_homme;

    if (genre == 'H' || genre == 'h') {
        if (rep == 'O' || rep == 'o') {
            return tot_homme;
        } else {
            if (cat == 'C' || cat == 'c') {
                return p->nmb.conducteur.homme;
            } else if (cat == 'P' || cat == 'p') {
                return p->nmb.passager.homme;
            } else {
                return p->nmb.pieton.homme;
            }
        }
    } else if (genre == 'F' || genre == 'f') {
        if (rep == 'O' || rep == 'o') {
            return tot_femme;
        } else {
            if (cat == 'C' || cat == 'c') {
                return p->nmb.conducteur.femme;
            } else if (cat == 'P' || cat == 'p') {
                return p->nmb.passager.femme;
            } else {
                return p->nmb.pieton.femme;
            }
        }
    } else {
        if (rep == 'O' || rep == 'o') {
            return tot_autre;
        } else {
            if (cat == 'C' || cat == 'c') {
                return p->nmb.conducteur.autre;
            } else if (cat == 'P' || cat == 'p') {
                return p->nmb.passager.autre;
            } else {
                return p->nmb.pieton.autre;
            }
        }
    }
}

float Statistique_tranche_age(Chainon *p) {
    if (p == NULL) {
        printf("La liste est vide.\n");
        return 0;
    }

    int tr_age = demander_tranche_age();
    char genre = demander_genre();
    char rep = demander_general(genre);
    char cat = '0';//valeur au pif faut juste pas que ca valide la boucle donc pas m,p ou c
    if (rep == 'N' || rep == 'n') {
        cat = demander_cat();
    }

    int stat_globale = 0;
    int total_global = 0;
    Chainon *courant = p;

    printf("\n--- Statistiques par tranche d'age (ecart de %d ans) ---\n", tr_age);

    while (courant != NULL) {
        int debut = (courant->age / tr_age) * tr_age;
        int fin = debut + tr_age - 1;
        int stat_tranche = 0;
        int total_tranche = 0;

        while (courant != NULL && courant->age <= fin) {
            int total_age = 0;
            stat_tranche += Statistique_age(courant, &total_age, genre, rep, cat);
            total_tranche += total_age;
            courant = courant->suivant;
        }

        if (total_tranche > 0) {
            float pourcentage = ((float)stat_tranche / total_tranche) * 100.0f;
            printf("Tranche %d - %d ans : %d / %d (%.2f%%)\n",// quand on met %% c'est pour que lors de l'affichage on ai ...% (IA)
                   debut, fin, stat_tranche, total_tranche, pourcentage);
            stat_globale += stat_tranche;
            total_global += total_tranche;
        }
    }

    if (total_global == 0) {
        printf("Aucune donnee exploitable.\n");
        return 0.0f;
    }

    float ratio_global = (float)stat_globale / total_global;
    printf("\nTotal global : %d / %d (%.2f%%)\n",
           stat_globale, total_global, ratio_global * 100.0f);

    return ratio_global;
}

Chainon *initialisation_Liste(Chainon *p, FILE *f) {
    int a, b, c, d, e, w, g, h, i;
    char ligne[1000];
    Chainon *t;

    while (fgets(ligne, sizeof(ligne), f) != NULL) {
        if (sscanf(ligne, "%d;%d;%d;%d;%d;%d;%d;%d;%d", &a, &b, &c, &d, &e, &w, &g, &h, &i) == 9) {
            int age = a - h;
            t = rechercheAge(p, age);
            if (t == NULL) {
                p = insertChainonCroissant(age, p);
                t = rechercheAge(p, age);
            }

            if (e == 1) {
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
        }
    }
    return p;
}

void libererListe(Chainon *p) {
    Chainon *suivant;
    while (p != NULL) {
        suivant = p->suivant;
        free(p);
        p = suivant;
    }
}

void debug(Chainon *p) {
    while (p != NULL) {
        printf("Age %d : conducteur(H=%d, F=%d, A=%d)\n",
               p->age, p->nmb.conducteur.homme, p->nmb.conducteur.femme, p->nmb.conducteur.autre);
        p = p->suivant;
    }
}


// Affiche la pyramide des ages pour le groupe choisi 
void afficher_pyramide(Chainon *p) {
    if (p == NULL) {
        printf("La liste est vide.\n");
        return;
    }

    // 1. L'utilisateur choisit son groupe (ex : femmes + conductrices)
    char genre = demander_genre();
    char rep = demander_general(genre);
    char cat = '0';
    if (rep == 'N' || rep == 'n') {
        cat = demander_cat();
    }

    // 2. Premier passage : on compte le groupe choisi et tout le monde
    int total_groupe = 0;
    int total_tous = 0;
    Chainon *courant = p;
    while (courant != NULL) {
        int total_age = 0;
        total_groupe += Statistique_age(courant, &total_age, genre, rep, cat);
        total_tous += total_age;
        courant = courant->suivant;
    }

    if (total_groupe == 0) {
        printf("Aucune personne ne correspond a ce choix.\n");
        return;
    }

    // 3. Phrase de resume (ex : "12.34% des personnes impliquees...")
    printf("\n%.2f%% des personnes impliquees dans un accident font partie de ce groupe (%d sur %d).\n",
           (float)total_groupe / total_tous * 100.0f, total_groupe, total_tous);

    // 4. Deuxieme passage : une ligne par age
    printf("\n--- Pyramide des ages (1 '|' = 0.25%% du groupe) ---\n");
    courant = p;
    while (courant != NULL) {
        int total_age = 0;
        int nb = Statistique_age(courant, &total_age, genre, rep, cat);

        if (nb > 0) {
            float pourcentage = (float)nb / total_groupe * 100.0f;
            int nb_barres = (int)(pourcentage * 4);

            printf("%3d ans | ", courant->age);
            for (int i = 0; i < nb_barres; i++) {
                printf("|");
            }
            printf(" %.3f%% (%d)\n", pourcentage, nb);
        }
        courant = courant->suivant;
    }
}

int main(int argc, char **argv) {
    if (argc != 2 && argc != 3) {
        printf("\nErreur dans le nombre d'arguments\n");
        printf("Utilisation : %s <fichier.csv>\n", argv[0]);
        exit(1);
    }

    char *nom_fichier;
    if (argc == 2) {
        nom_fichier = argv[1];
    } else {
        nom_fichier = argv[2];
    }

    FILE *f = fopen(nom_fichier, "r");
    if (f == NULL) {
        printf("Erreur ouverture fichier\n");
        exit(1);
    }

    char temp[1000]; // pour sauter la premiere ligne
    fgets(temp, sizeof(temp), f);

    Chainon *p = NULL;
    p = initialisation_Liste(p, f);

    //float resultat = Statistique_tranche_age(p);
    //printf("Proportion globale retournee : %f\n", resultat);

    afficher_pyramide(p);

    fclose(f);
    libererListe(p);
    return 0;
}
