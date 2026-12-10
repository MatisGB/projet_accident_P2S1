#include "crashData.h"

Vehicule * insertTrie(int a, int b, Vehicule *pliste){
  Vehicule *n = creationVehicule(a,b);   // a = purpose, b = id

  if(pliste == NULL || b < pliste->vehicule_id){   // vide ou début
    n->suivant = pliste;
    return n;
  }

  Vehicule *p = pliste;
  while(p->suivant != NULL && p->suivant->vehicule_id < b){
    p = p->suivant;
  }
  n->suivant = p->suivant;   // milieu ou fin
  p->suivant = n;
  return pliste;
}

Chainon * insertAlphabetique(Chainon * pliste, char *m){
	Chainon * n = creationChainon(m);
	if(pliste==NULL){        			// liste vide
		return creationChainon(m);
	}
	if(strcmp(n->mot , pliste->mot)<0){  // debut liste 
		pliste->precedent = n;
		n->suivant = pliste;
		return n;
	}
	Chainon * p = pliste;
	while(p->suivant != NULL && strcmp(p->suivant->mot, n-> mot)<0){  // au millieu 
		p=p->suivant;
	}
	if(p->suivant != NULL){
		p->suivant->precedent=n;
		n->suivant = p->suivant;
		n->precedent= p;
		p->suivant = n;
		}
	else{
		n->precedent= p;
		p->suivant =n;	
	}
	
	return pliste;	
}

Vehicule * creationVehicule( int a , int b){
  Vehicule * nouveau = malloc(sizeof(Vehicule));
  if ( nouveau == NULL ){
    exit(1);
  }
  nouveau->purpose = a;
  nouveau->vehicule_id = b;
  nouveau->suivant = NULL;
  return nouveau;

}

// fonction pour insérer un chainon au début 
Vehicule * insertDebut ( int a, int b, Vehicule *p1 ){
  Vehicule * n= creationVehicule(a,b);
  n->suivant=p1;
  p1=n;
  return p1;
  }
  
//fonction pour insérer un chainon à la fin 
Vehicule * insertFin(int a, int b, Vehicule*pliste){
  Vehicule *n= creationVehicule(a,b);
  if(pliste==NULL){
    return n;
  }
  else{
    Vehicule *p1= pliste ;
    while(p1-> suivant != NULL){
     p1=p1->suivant;
    }
    p1-> suivant = n;
    return pliste;
  }
}

pArbre creationArbre(char* a){
	Arbre *n = malloc(sizeof(Arbre));
	if (n==NULL){
		exit(1);
	}	
	n->elmt=malloc(sizeof(char)*(strlen(a)+1));
    	strcpy(n->elmt,a);
    	n->fg=NULL;
	n->fd=NULL;
	n->eq=0;
	n->v=
	return n;
}

int max(int a, int b){
	if(a>b){
		return a;
	}
	else{
		return b;
	}
}

int min3( int a, int b , int c){
	if(a<b && a<c){
		return a;
	} 
	else if (a>b && c>b){
		return b;
	}
	else{
		return c;
	}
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
	a->eq = eq_a - max(eq_p , 0 ) + 1;
	pivot->eq = min3( eq_a + 2 , eq_a+eq_p+2 , eq_p + 1);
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
	a->eq = eq_a - min(eq_p , 0 ) - 1;
	pivot->eq = max3( eq_a - 2 , eq_a + eq_p-2 , eq_p - 1);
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

pArbre insertionAVL(pArbre a, char *e, int *h) {
    if (a == NULL) {
        *h = 1;
        return creationArbre(e);
    }
    else if (strcmp(e , a->elmt)<0) {  // ( ici c'est < )mettre des strcmp pour compzarer les chaines de caratere mais comment savoir si c'est superieur ou inferieur pour le mettre dans la bonne branche de l'AVL et faire les bonnes rotations
        a->fg = insertionAVL(a->fg, e, h);
        *h = -*h;
    }
    else if (strcmp(e , a->elmt)>0) { // ici c'est > 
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

void afficheInfixe(pArbre a){
    if(a!=NULL){
        afficheInfixe(a->fg);
        printf("%s eq=%d \n", a->elmt , a->eq);
        afficheInfixe(a->fd);
    }

}

pArbre * initialisationAVL(FILE * f){
	Arbre * a = NULL;
	int e;
    	int l, m, n, o, p, q, r, s, t;
	while(fscanf(f,"%d;%d;%d;%d;%d;%d;%d;%d;%d",&l,&m,&n,&o,&p,&q,&r,&s,&t)==9){
	char x[50];
	 intVersChaine(l, x,49) ; // avec l le premiere colone du tableau ( année ) et x la chaine de caractere qui correspond à cette année 
        char y[50];
         intVersChaine(m, y, 49) ; // avec m la deuxieme colone du tableau ( vdhicule ID ) et y la chaine de caractere qui correspond au vehicule ID 
        char *nmb  = concatenerChaines(x, y);
        a=insertionAVL(a, nmb, &e);
        
       
	
        
	}
	 printf("\n ---------------------\n");
        afficheInfixe(a);
	
}


// Fonction pour concaténer deux chaînes
char* concatenerChaines( char *str1, char *str2) {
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
	/*do{
		printf("quelle année voulez vous consulter ?");
		scanf("%d", &a);
	}while(a<2005 || a>2024);
	intVersChaine(a, chaineA, sizeof(chaineA));
	//do{
		printf("donnez l'ID de l'accident dont vous voulez le recapitulatif");
		scanf("%d", &i);
	//}while(rechercheAVL  ); //a faire
	intVersChaine(i, chaineI, sizeof(chaineI));
	
	char *resultat = concatenerChaines(chaineA, chaineI);
	if (resultat != NULL) {
        printf("%s\n", resultat); 
        free(resultat);
    }
	*/
	initialisationAVL( f);

	return 0;
}



