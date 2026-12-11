#include "YearData.h"
#include "AgeData.h"
#include "CrashData.h"

int main(int argc, char **argv) {
	if (argc != 3) {
        printf("\nErreur dans le nombre d'arguments\n");
        exit(1);
    }

    FILE *f = fopen(argv[2], "r");
    if (f == NULL) {
        printf("Erreur ouverture fichier\n");
        exit(1);
    }


    char temp[1000];
	if(fgets(temp, 999, f) == NULL){   //pour ne pas lire la premiere ligne et pour verifier que le fichier n'est pas vide ( aide de l'IA)
		printf("Erreur : fichier vide\n");
		exit(1);
	}


    if (strcmp(argv[1], "CRASH_DATA") == 0) {//partie crash data
    pArbre racine = initialisationAVL(f);
	menu(racine);
	libererAVL(racine);
	}
	else if (strcmp(argv[1], "YEAR_DATA") == 0) {//partie year data
    	Annee donnee[TAILLE];
    	remplir_donnee(donnee,f);
    	char z=affiche_annee(donnee);
    	while (z== 'O'|| z=='o'){
        	z=affiche_annee(donnee);
    	}
    	printf(" ~-~-~-~-~-~-~-~-~-~-~-~-~-~-~-\n\n");	
   	 printf("bonne journée !! \n\n");
	}
	else if (strcmp(argv[1], "AGE_DATA") == 0) { //partie age data
    	Chainon *p = NULL;
    	p = initialisation_Liste(p, f);
    	Statistique_tranche_age(p);
		libererListe(p);
	}
	else {
    	printf("Erreur : mode inconnu, veuillez ecrire CRASH_DATA ou YEAR_DATA ou AGE_DATA selon ce que vous voulez consulter\n");
    	exit(1);
	}
	fclose(f);
    return 0;

}
