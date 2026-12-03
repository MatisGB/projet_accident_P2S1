#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int homme;
    int femme;
    int autre;

}Genre;

typedef struct{
    Genre pieton;
    Genre conducteur;
    Genre passager;
}Stat;




typedef struct chainon{ 
    Stat nmb  ;
    int age;
    struct chainon *suivant;
}Chainon;


Chainon * insertChainonCroissant( int l, Chainon *pliste);
Chainon * rechercheAge(Chainon *pliste,int e );
Stat initialisationStat();
Chainon * creationChainon(int e);
Chainon* initialisation_Liste(Chainon *p ,FILE * f);
void debug(Chainon *p);
Chainon * initialisation_Liste(Chainon *p ,FILE * f);
float Statistique_tranche_age(Chainon *p);
int Statistique_age(Chainon *p,int *total);
char demander_cat();
char demander_genre();
int demander_tranche_age();







