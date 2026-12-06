

#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int homme;
    int femme;
    int autre;
} Genre;

typedef struct {
    Genre pieton;
    Genre conducteur;
    Genre passager;
} Stat;

typedef struct chainon {
    Stat nmb;
    int age;
    struct chainon *suivant;
} Chainon;

Chainon *insertChainonCroissant(int age, Chainon *pliste);
Chainon *rechercheAge(Chainon *pliste, int age);
Stat initialisationStat();
Chainon *creationChainon(int age);
Chainon *initialisation_Liste(Chainon *p, FILE *f);
void libererListe(Chainon *p);
void debug(Chainon *p);

int demander_tranche_age();
char demander_genre();
char demander_cat();
char demander_general(char genre);

int Statistique_age(Chainon *p, int *total, char genre, char rep, char cat);
float Statistique_tranche_age(Chainon *p);


void afficher_pyramide(Chainon *p);
