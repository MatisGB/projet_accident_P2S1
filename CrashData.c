#include "CrashData.h"


void viderr_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

Vehicule * rechercheVehicule(Vehicule * pliste, int id){ //recherche un vehicule dans la liste 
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

Vehicule * insertTrie_id(int a, int b, Vehicule *pliste){ // insert les chainons en fonction des ID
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

/*void afficheInfixe(pArbre a){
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
}*/

pArbre initialisationAVL(FILE * f){ // coeur du programme avec insertion AVL
	Arbre * a = NULL;
	int e;
    	int l, m, n, o, p, q, r, s, t;
	while(fscanf(f,"%d;%d;%d;%d;%d;%d;%d;%d;%d",&l,&m,&n,&o,&p,&q,&r,&s,&t)==9){
		char x[50];
	 	intVersChaine(l, x,49) ; // avec l le premiere colone du tableau ( année ) et x la chaine de caractere qui correspond à cette année 
        char y[50];
        intVersChaine(m, y, 49) ; // avec m la deuxieme colone du tableau ( colision ID ) et y la chaine de caractere qui correspond au vehicule ID 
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

	
	return a;
}

void afficheType(int type){
	if(type == 1){ 
		printf("conducteur");
	}
	else if(type == 2){ 
		printf("passager"); 
	}
	else if(type == 3){ 
		printf("piéton"); 
	}
	else{ 
		printf("type inconnu"); 
	}
}

void afficheGenre(int genre){
	if(genre == 1){ 
		printf("homme"); 
	}
	else if(genre == 2){ 
		printf("femme"); 
	}
	else{ 
		printf("genre non relevé"); 
	}
}

void afficheGravite(int gravite){
	if(gravite == 1){ 
		printf("indemne");
	}
	else if(gravite == 2){ 
		printf("tué"); 
	}
	else if(gravite == 3){ 
		printf("blessé grave"); 
	}
	else if(gravite == 4){ 
		printf("blessé léger"); 
	}
	else{ 
		printf("gravité inconnue"); 
	}
}

void afficheTrajet(int purpose){
	if(purpose <= 0){ 
		printf("non renseigné"); 
	}   
	else if(purpose == 1){ 
		printf("domicile - travail"); 
	}
	else if(purpose == 2){ 
		printf("domicile - école"); 
	}
	else if(purpose == 3){ 
		printf("courses"); 
	}
	else if(purpose == 4){ 
		printf("déplacement professionnel"); 
	}
	else if(purpose == 5){ 
		printf("loisirs"); 
	}
	else{ 
		printf("autre"); 
	}                    
}

// affiche les véhicules d'un accident et les victimes de chacun
void afficheAccident(pArbre acc){ // aide de lIA pour l'affichage 
	Vehicule *v = acc->v;
	while(v != NULL){ 		// boucle sur les vehicules
		printf("\nVéhicule %d - trajet : ", v->vehicule_id);
		afficheTrajet(v->purpose);
		printf("\n");
		Victime *vic = v->victimes;
		while(vic != NULL){			// boucle sur les victimes 
			printf("   - ");
			afficheType(vic->type);
			printf(", ");
			afficheGenre(vic->genre);
			printf(", %d ans, ", vic->age);
			afficheGravite(vic->gravite);
			printf("\n");
			vic = vic->suivant;
		}
		v = v->suivant;
	}
}



void menu(pArbre racine){	//demande l'utilisateur ce qu'il veut rechercher
	int annee = 0;
	int id = 0;
	int valide;
	char rep = '0';
	do{
		// saisie de l'année : on redemande tant qu'elle est invalide
		do{
			valide = 1;
			printf("\ndonnez l'annee que vous voulez consulter (entre 2005 et 2024) : ");
			if (scanf(" %d", &annee) != 1) {
				viderr_buffer();
				valide = 0;
			} else if (getchar() != '\n') {
				viderr_buffer();
				valide = 0;
			} else if (annee < 2005 || annee > 2024) {
				valide = 0;
			}
			if (!valide) {
				printf("Erreur : saisie invalide\n");
			}
		}while(!valide);

		// saisie de l'ID : on redemande tant qu'il est invalide
		do{
			valide = 1;
			printf("ID de l'accident : ");
			if (scanf(" %d", &id) != 1) {
				viderr_buffer();
				valide = 0;
			} else if (getchar() != '\n') {
				viderr_buffer();
				valide = 0;
			}
			if (!valide) {
				printf("Erreur : saisie invalide\n");
			}
		}while(!valide);

		char x[50];
		char y[50];
		intVersChaine(annee, x, 49);
		intVersChaine(id, y, 49);
		char *cle = concatenerChaines(x, y);   // même clé que dans la lecture
		if(cle == NULL){
			exit(1);
		}
		pArbre acc = rechercheAVL(racine, cle);
		if(acc == NULL){
			printf("Aucun accident ne correspond\n");
		}
		else{
			afficheAccident(acc);
		}
		free(cle);

		// on demande s'il veut recommencer ou arrêter
		do{
			printf("\nVoulez-vous consulter une autre annee ? (repondez par O pour oui ou N pour non)\n");
			if (scanf(" %c", &rep) != 1) {
				viderr_buffer();
				rep = '0';
			} else if (getchar() != '\n') {
				viderr_buffer();
				rep = '0';
			}
		}while(rep != 'O' && rep != 'o' && rep != 'N' && rep != 'n');

	}while(rep == 'O' || rep == 'o');
}




void libererAVL(pArbre a){			// libère tout l'AVL : sous-arbres, victimes, véhicules, puis le nœud
	if(a != NULL){
		libererAVL(a->fg);
		libererAVL(a->fd);

		Vehicule *v = a->v;
		while(v != NULL){
			Victime *vic = v->victimes;
			while(vic != NULL){
				Victime *tmpVic = vic;    // on garde l'adresse
				vic = vic->suivant;       // on avance
				free(tmpVic);             // puis on libère
			}
			Vehicule *tmpV = v;
			v = v->suivant;
			free(tmpV);
		}

		free(a->elmt);    // la clé
		free(a);          // le nœud
	}
}
