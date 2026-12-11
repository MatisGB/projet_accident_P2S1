#include "CrashData.h"

int max(int a, int b){
	if(a>b){
		return a;
	}
	else{
		return b;
	}
}

int min3(int a, int b, int c){
	return min(min(a, b), c);
}

int min(int a, int b){
	if(a < b){
		return a;	
	}
	else{
		return b;
	}
}

int max3( int a, int b, int c){
	int m = a;
	if(b > m){
		m = b;
	}
	if(c > m){
		m = c;
	}
	return m;
}


pArbre rotationDroite(pArbre a){
	int eq_a;
	int eq_p;
	pArbre pivot = a->fg;
	a->fg=pivot->fd;
	pivot->fd=a;
	eq_a = a->eq;
	eq_p = pivot->eq;
	a->eq = eq_a - min(eq_p, 0) + 1;
	pivot->eq = max3(eq_a + 2, eq_a + eq_p + 2, eq_p + 1);
	a = pivot;
	return a;	
}

pArbre rotationGauche(pArbre a){
	int eq_a;
	int eq_p;
	pArbre pivot = a->fd;
	a->fd=pivot->fg;
	pivot->fg=a;
	eq_a = a->eq;
	eq_p = pivot->eq;
	a->eq = eq_a - max(eq_p, 0) - 1;
	pivot->eq = min3(eq_a - 2, eq_a + eq_p - 2, eq_p - 1);
	a = pivot;
	return a;	
}

pArbre doubleRotationDroite(pArbre a){
	a->fg=rotationGauche(a->fg);
	a=rotationDroite(a);
	return a;
}

pArbre doubleRotationGauche(pArbre a){
	a->fd=rotationDroite(a->fd);
	a=rotationGauche(a);
	
	return a;
}

pArbre equilibrage ( pArbre a){
	if(a->eq==-2){
		// rotation droite 
		if(a->fg->eq== 1){
			a=doubleRotationDroite(a);
		}
		else{
			a=rotationDroite(a);
		}
	}
	if(a->eq == 2){
		//rotation gauche
		a = a->fd->eq == -1 ? doubleRotationGauche(a) : rotationGauche(a);
	}
	return a;
}



char* concatenerChaines( char *str1, char *str2) {		// Fonction pour concaténer deux chaînes (aide de l'IA et de la professeure )
    if (str1 == NULL || str2 == NULL) {
        return NULL;
    }

    // Calculer la longueur totale nécessaire (+1 pour le caractère nul '\0')
   int len1 = strlen(str1);
    int len2 = strlen(str2);
    char *resultat = malloc(len1 + len2 + 1);

    if (resultat == NULL) {
        return NULL; // Gestion de l'échec d'allocation mémoire
    }

    // Copier la première chaîne et concaténer la seconde
    strcpy(resultat, str1);
    strcat(resultat, str2);

    return resultat;
}




void intVersChaine(int nombre, char *str, size_t tailleMax) {		// Fonction qui prend un int et le convertit en chaîne de caractères (aide de l'IA et de la professeure)
    snprintf(str, tailleMax, "%d", nombre);
}
