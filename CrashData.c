#include "CrashData.h"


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
  nouveau->victimes = NULL;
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

Victime * ajoutVictime(Victime *pliste, int age, int genre, int type, int gravite){
	Victime *nouveau = malloc(sizeof(Victime));
	if(nouveau == NULL){
		exit(1);
	}
	nouveau->age = age;
	nouveau->genre = genre;
	nouveau->type = type;
	nouveau->gravite = gravite;
	nouveau->suivant = pliste;   
	return nouveau;
}

pArbre rechercheAVL(pArbre a, char *cle){ //cherche un accident dans l'AVL à partir de sa clé (chaine de caratere annee + id).
	if(a == NULL){
		return NULL;                       // pas trouvé
	}
	if(strcmp(cle, a->elmt) < 0){
		return rechercheAVL(a->fg, cle);
	}
	if(strcmp(cle, a->elmt) > 0){
		return rechercheAVL(a->fd, cle);
	}
	return a;                              // trouvé
}


pArbre insertionAVL(pArbre a, char *e, int *h, int purpose, int id) {
	
    if (a == NULL) {
        *h = 1;
        return creationArbre(e, purpose ,id);
    }
    else if (strcmp(e , a->elmt)<0) {  // ( ici c'est < )mettre des strcmp pour comparer les chaines de caratere mais comment savoir si c'est superieur ou inferieur pour le mettre dans la bonne branche de l'AVL et faire les bonnes rotations
        a->fg = insertionAVL(a->fg, e, h, purpose, id);
        *h = -*h;
    }
    else if (strcmp(e , a->elmt)>0) { // ici c'est > 
        a->fd = insertionAVL(a->fd, e, h, purpose, id);
    }
    else {   // l'accident existe déjà
   		*h = 0;
    	Vehicule *veh = rechercheVehicule(a->v, id);   // on cherche par l'identifiant
    	if (veh == NULL) {                             // il n'existe pas : on le crée
        	a->v = insertTrie_id(purpose, id, a->v);
    	}
    	else if (veh->purpose <= 0) {                  // il existe, sans trajet connu
        	veh->purpose = purpose;
    	}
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
	if(a != NULL){
		afficheInfixe(a->fg);
		printf("Accident %s (eq=%d)\n", a->elmt, a->eq);
		Vehicule *v = a->v;           // tête de la liste
		while(v != NULL){
			printf("   vehicule %d, trajet %d\n", v->vehicule_id, v->purpose);
			Victime *p = v->victimes;
				while(p != NULL){
					printf("      age %d, genre %d, type %d, gravite %d\n", p->age, p->genre, p->type, p->gravite);
					p = p->suivant;
				}
			v = v->suivant;
		}
		afficheInfixe(a->fd);
	}
}

pArbre initialisationAVL(FILE * f){
	Arbre * a = NULL;
	int e;
    	int l, m, n, o, p, q, r, s, t;
	while(fscanf(f,"%d;%d;%d;%d;%d;%d;%d;%d;%d",&l,&m,&n,&o,&p,&q,&r,&s,&t)==9){
		char x[50];
	 	intVersChaine(l, x,49) ; // avec l le premiere colone du tableau ( année ) et x la chaine de caractere qui correspond à cette année 
        char y[50];
        intVersChaine(m, y, 49) ; // avec m la deuxieme colone du tableau ( vdhicule ID ) et y la chaine de caractere qui correspond au vehicule ID 
        char *nmb  = concatenerChaines(x, y);
		if(nmb == NULL){                       
    		exit(1);
		}
        a=insertionAVL(a, nmb, &e, t, n); 
		pArbre acc = rechercheAVL(a, nmb);                  // l'accident de la ligne
		Vehicule *veh = rechercheVehicule(acc->v, n);       // son véhicule
		veh->victimes = ajoutVictime(veh->victimes, l - s, r, p, q);
		free(nmb);       
	}

	if(!feof(f)){   // on n'est pas arrivé à la fin du fichier
		printf("Erreur : format de ligne invalide dans le fichier\n");
		exit(1);
	}

	printf("\n ---------------------\n");
    afficheInfixe(a);
	return a;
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
