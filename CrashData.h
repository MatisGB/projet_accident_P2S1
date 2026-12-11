#include<stdio.h>
#include<stdlib.h>
#include <string.h>

typedef struct victime{
	struct victime * suivant;
	int age;
	int genre;
	int type;
	int gravite;
}Victime;


typedef struct vehicule{
	struct vehicule * suivant;
	int purpose;
	int vehicule_id;
	Victime * victimes;
}Vehicule;

typedef struct arbre {
	char* elmt;
	struct arbre * fg;
	struct arbre * fd;
	Vehicule * v;
	int eq;
}Arbre;

typedef Arbre* pArbre;

//void afficheInfixe(pArbre a);
pArbre initialisationAVL(FILE * f);
char* concatenerChaines( char *str1, char *str2);
void intVersChaine(int nombre, char *str, size_t tailleMax);
pArbre insertionAVL(pArbre a, char *e, int *h, int x, int y) ;
pArbre equilibrage ( pArbre a);
pArbre doubleRotationGauche(pArbre a);
pArbre doubleRotationDroite(pArbre a);
pArbre rotationGauche(pArbre a);
pArbre rotationDroite(pArbre a);
pArbre creationArbre(char* a, int b, int c);
int max(int a, int b);
int min3( int a, int b , int c);
int max3( int a, int b, int c);
int min(int a, int b);
Vehicule * creationVehicule( int a , int b);
Vehicule * insertTrie_id(int a, int b, Vehicule *pliste);
Vehicule * rechercheVehicule(Vehicule * pliste, int id);
void viderr_buffer();

Victime * ajoutVictime(Victime *pliste, int age, int genre, int type, int gravite);
pArbre rechercheAVL(pArbre a, char *cle);
void afficheAccident(pArbre acc);
void menu(pArbre racine);
void libererAVL(pArbre a);
void afficheType(int type);
void afficheGenre(int genre);
void afficheGravite(int gravite);
void afficheTrajet(int purpose);
