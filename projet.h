#include <stdio.h>
#include <stdlib.h>

#define TAILLE 20

typedef struct {
    int accident; 
    int indemne;
    int tue;
    int blesse_grave;
    int blesse_leger;
}Annee;

int max(int a ,int b );
void remplir_donnee(Annee tab[],FILE * f);
void vide_buffer();
char affiche_annee(Annee donnee[]);
