#include "crashData.h"


Vehicule * rechercheVehicule(Vehicule * pliste, int id){
	Vehicule * n = pliste;
	int d ;
	while( n != NULL){
		d = n->vehicule_id;
		if ( d == id ){
			return n;
		}
		n=n->suivant;
	}
	return NULL;
}

Vehicule * insertTrie_id(int a, int b, Vehicule *pliste){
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



pArbre creationArbre(char* a, int b, int c){
	Arbre *n = malloc(sizeof(Arbre));
	if (n==NULL){
		exit(1);
	}	
	n->elmt=malloc(sizeof(char)*(strlen(a)+1));
    	strcpy(n->elmt,a);
    	n->fg=NULL;
	n->fd=NULL;
	n->eq=0;
	n->v=insertTrie_id(b, c, NULL);
	return n;
}



pArbre insertionAVL(pArbre a, char *e, int *h, int x, int y) {
	
    if (a == NULL) {
        *h = 1;
        return creationArbre(e, x ,y);
    }
    else if (strcmp(e , a->elmt)<0) {  // ( ici c'est < )mettre des strcmp pour comparer les chaines de caratere mais comment savoir si c'est superieur ou inferieur pour le mettre dans la bonne branche de l'AVL et faire les bonnes rotations
        a->fg = insertionAVL(a->fg, e, h, x, y);
        *h = -*h;
    }
    else if (strcmp(e , a->elmt)>0) { // ici c'est > 
        a->fd = insertionAVL(a->fd, e, h, x, y);
    }
    else {
        *h = 0;
        rechercheVehicule(a->v, x);
        // if(rechercheVehivule == NULL){
        	//creer le vehicule
        //}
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
        	a=insertionAVL(a, nmb, &e, n, t);        
	}
	printf("\n ---------------------\n");
        afficheInfixe(a);
	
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
