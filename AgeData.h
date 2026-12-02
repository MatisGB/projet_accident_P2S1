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




