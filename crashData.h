#include<stdio.h>
#include<stdlib.h>
#include <string.h>

typedef struct arbre {
	char* elmt;
	struct arbre * fg;
	struct arbre * fd;
	int eq;
}Arbre;

typedef Arbre* pArbre;

void afficheInfixe(pArbre a);
pArbre * initialisationAVL(FILE * f);
char* concatenerChaines(const char *str1, const char *str2);
void intVersChaine(int nombre, char *str, size_t tailleMax);
pArbre insertionAVL(pArbre a, char *e, int *h) ;
pArbre equilibrage ( pArbre a);
pArbre doubleRotationGauche(pArbre a);
pArbre doubleRotationDroite(pArbre a);
pArbre rotationGauche(pArbre a);
pArbre rotationDroite(pArbre a);
pArbre creationArbre(char* a);
int max(int a, int b);
int min( int a, int b , int c);
