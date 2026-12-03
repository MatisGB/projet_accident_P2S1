#include "crashData.h"

pArbre creationArbre(int a){
	Arbre *n = malloc(sizeof(Arbre));
	if (n==NULL){
		exit(1);
	}	
	n->elmt=a;
	n->fg=NULL;
	n->fd=NULL;
	n->eq=0;
	return n;
}

pArbre rotationDroite(pArbre a){
	int eq_a;
	int eq_p;
	pArbre pivot = a->fg;
	a->fg=pivot->fd;
	pivot->fd=a;
	eq_a = a->eq;
	eq_p = pivot->eq;
	a->eq = eq_a - max(eq_p , 0 ) + 1;
	pivot->eq = min( eq_a - 2 , eq_a+eq_p-2 , eq_p + 1);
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
	a->eq = eq_a - max(eq_p , 0 ) - 1;
	pivot->eq = min( eq_a - 2 , eq_a+eq_p-2 , eq_p - 1);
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

pArbre insertionAVL(pArbre a, char e, int *h) {
    if (a == NULL) {
        *h = 1;
        return creationArbre(e);
    }
    else if (e < a->elmt) {  // mettre des strcmp pour compzarer les chaines de caratere 
        a->fg = insertionAVL(a->fg, e, h);
        *h = -*h;
    }
    else if (e > a->elmt) {
        a->fd = insertionAVL(a->fd, e, h);
    }
    else {
        *h = 0;
        return a;
    }

    if (*h != 0) {
        a->eq += *h;

        if (a->eq == 0) {
            *h = 0;
        }
        else if (a->eq == 2 || a->eq == -2) {
            a = equilibrage(a);
            *h = 0;
        }
        else {
            *h = 1;
        }
    }

    return a;
}

AVL * initialisationAVL(FILE * f){
	Arbre * pArbre = NULL;
	while(fscanf(f,"%d;%d;%d;%d;%d;%d;%d;%d;%d",&a,&b,&c,&d,&e,&w,&g,&h,&i)==9){
		char[50] =
	
	
	
	}
	
}


// Fonction pour concaténer deux chaînes
char* concatenerChaines(const char *str1, const char *str2) {
    if (str1 == NULL || str2 == NULL) {
        return NULL;
    }

    // Calculer la longueur totale nécessaire (+1 pour le caractère nul '\0')
    size_t len1 = strlen(str1);
    size_t len2 = strlen(str2);
    char *resultat = malloc(len1 + len2 + 1);

    if (resultat == NULL) {
        return NULL; // Gestion de l'échec d'allocation mémoire
    }

    // Copier la première chaîne et concaténer la seconde
    strcpy(resultat, str1);
    strcat(resultat, str2);

    return resultat;
}



// Fonction qui prend un int et le convertit en chaîne de caractères
void intVersChaine(int nombre, char *str, size_t tailleMax) {
    snprintf(str, tailleMax, "%d", nombre);
}


int main(int argc, char ** argv){
	if(argc!=3){
		printf("\n erreur dans le nombre d'argument \n");
		exit(1);
	}
	    
	FILE *f= fopen(argv[2],"r");
	if(f==NULL){
		printf("Erreur ouverture fichier \n");
		exit(1);	
	}
	
	char temp[1000]; //pour ne pas lire la premiere ligne
	fgets(temp,999,f);
	
	
	int a;
	char chaineA[20];	// Tableau assez grand pour stocker un int standard
	int i;
	char chaineI[20];
	do{
		printf("quelle année voulez vous consulter ?");
		scanf("%d", &a);
	}while(a<2005 || a>2024);
	intVersChaine(a, chaineA, sizeof(chaineA));
	do{
		printf("donnez l'ID de l'accident dont vous voulez le recapitulatif");
		scanf("%d", &i);
	}while(rechervheAVL a faire );
	intVersChaine(i, chaineI, sizeof(chaineI));
	
	char *resultat = concatenerChaines(chaineA, chaineI);
	if (resultat != NULL) {
        printf("%s\n", resultat); 
        free(resultat);
    }



	return 0;
}
