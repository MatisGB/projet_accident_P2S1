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

void vider_buffer();
Chainon *insertChainonCroissant(int age, Chainon *pliste);
Chainon *rechercheAge(Chainon *pliste, int age);
Stat initialisationStat();
Chainon *creationChainon(int age);
Chainon *initialisation_Liste(Chainon *p, FILE *f);
void libererListe(Chainon *p);


int demander_tranche_age();
char demander_genre();
char demander_cat();
char demander_general();
char demander_choix_general();

int calculer_total_fichier(Chainon *p);
int Statistique_age(Chainon *p, char mode, char genre, char cat);
float Statistique_tranche_age(Chainon *p);
