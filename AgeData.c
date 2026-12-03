#include "AgeData.h"


Chainon * insertChainonCroissant( int l, Chainon *pliste){
  Chainon *n =creationChainon(l);
  Chainon * p = pliste ;
  
  if ( pliste == NULL ){
    return n;
  }
 
  if(n->age < pliste->age){
 
    n->suivant=pliste;
    return n;
  }
  while( p->suivant != NULL && p->suivant->age < n->age){
    p=p->suivant;
//    printf(" SALUT");
}
    if(p->suivant!=NULL){
      n->suivant = p->suivant;
      p->suivant = n;
      return pliste;
    }
    else {
      p->suivant =n;
      return pliste;
    }
}



Chainon * rechercheAge(Chainon *pliste,int e ){

    Chainon *n=pliste;
    while(n!=NULL){
        if(e==n->age){
            return n ;
        }
        n=n->suivant;
    }
    return NULL;
}

Stat initialisationStat(){
    Stat s;
    s.pieton.homme=0;
    s.pieton.femme=0;
    s.pieton.autre=0;

    s.conducteur.homme=0;
    s.conducteur.femme=0;
    s.conducteur.autre=0;

    s.passager.homme=0;
    s.passager.femme=0;
    s.passager.autre=0;
    return s;
}

Chainon * creationChainon(int e){
	Stat a=initialisationStat();
	Chainon * n=malloc(sizeof(Chainon));
	if(n==NULL){
		exit(2);
	}
	n->nmb=a;
    n->age=e;
	n->suivant=NULL;
	return n;
}

int demander_tranche_age(){
    int tr_age;
    do {
        printf("quelle écart de tranche d'age voulez-vous consulter ?(donnez un nombre )");
        scanf("%d",&tr_age);
    }while(tr_age<=0 );
    return tr_age;
}

char demander_genre(){
    char genre;
    do{
        printf("pour quel genre voulez vous voir des donées ? (homme/femme/autre)\n");
        printf("-tapez 'H' pour homme \n -tapez 'F' pour femme \n -tapez A pour autre \n ");
        scanf("%c",genre);
    } while (genre != 'h' || genre != 'H' || genre != 'f' || genre != 'F' || genre != 'a' || genre != 'A');

    return genre;
}

char demander_cat(){
    char cat;
     do{
            printf("pour quelle catégorie de personne voulez-vous voir les données ? (conducteur/passager/pieton)");
            printf("-tapez 'C' pour les conducteurs \n -tapez 'P' pour les passager \n -tapez 'M' pour les pieton/marcheur \n");
            scanf("%c",cat);
        }while(cat != 'C' || cat != 'c' || cat != 'P' || cat != 'p'|| cat != 'M' || cat != 'm');
    return cat;
}

int Statistique_age(Chainon *p,int *total){
    char rep;
    char genre=demander_genre();

    int tot_homme= p->nmb.conducteur.homme + p->nmb.passager.homme + p->nmb.pieton.homme ;
    int tot_femme= p->nmb.conducteur.femme + p->nmb.passager.femme + p->nmb.pieton.femme ;
    int tot_autre=p->nmb.conducteur.autre + p->nmb.passager.autre + p->nmb.pieton.autre ;
    if(genre=='H' || genre=='h'){
        do{
            printf("voulez vous les statistiques sur les homme en général ?(repondre par O pour oui et N pour non)\n si vous répondez non vous pourrez choisir entre les differente catégorie au sein des homme.\n");
            scanf("%d",&rep);
        }while(rep!='O' || rep!='o' || rep!='N' || rep!='n');
        
        if(rep=='O' || rep=='o'){
            return tot_homme;
        }
        else{
            char cat=demander_cat();
            if(cat=='C'|| cat=='c'){
                return p->nmb.conducteur.homme;
            }
            else if(cat=='P'|| cat=='p'){
                return p->nmb.passager.homme;
            }
            else{
                return p->nmb.pieton.homme;
            }
        }
    }
    else if(genre=='F' || genre=='f'){
        do{
            printf("voulez vous les statistiques sur les femmmes en général ?(repondre par O pour oui et N pour non)\n si vous répondez non vous pourrez choisir entre les differente catégorie au sein des femmes.\n");
            scanf("%d",&rep);
        }while(rep!='O' || rep!='o' || rep!='N' || rep!='n');
        
        if(rep=='O' || rep=='o'){
            return tot_femme;
        }
        else{
            char cat=demander_cat();
            if(cat=='C'|| cat=='c'){
                return p->nmb.conducteur.femme;
            }
            else if(cat=='P'|| cat=='p'){
                return p->nmb.passager.femme;
            }
            else{
                return p->nmb.pieton.femme;
            }
        }
    }
    else{
        do{
            printf("voulez vous les statistiques sur les personne dont on ne connait pas le genre en général ?(repondre par O pour oui et N pour non)\n si vous répondez par non vous pourrez choisir entre les differente catégorie au sein des personne dont on ne connait pas le genre.\n");
            scanf("%d",&rep);
        }while(rep!='O' || rep!='o' || rep!='N' || rep!='n');
        
        if(rep=='O' || rep=='o'){
            return  tot_autre;
        }
        else{
            char cat=demander_cat();
            if(cat=='C'|| cat=='c'){
                return p->nmb.conducteur.autre;
            }
            else if(cat=='P'|| cat=='p'){
                return p->nmb.passager.autre;
            }
            else{
                return p->nmb.pieton.autre;
            }
        }
    }
    * total= tot_autre + tot_femme + tot_homme;

}

float Statistique_tranche_age(Chainon *p){
    float stat_tranche=0.0;
    int total_age;
    int total_tranche;
    int tr_age=demander_tranche_age();
    for(int i=0;i<tr_age;i++){
        stat_tranche+= Statistique_age(p,&total_age);
        total_tranche+= total_age;
    }
    return stat_tranche/total_tranche;
}

Chainon * initialisation_Liste(Chainon *p ,FILE * f){ 
    int a,b,c,d,e,w,g,h,i;
    int test;
    Chainon *t;
    while(fscanf(f,"%d;%d;%d;%d;%d;%d;%d;%d;%d",&a,&b,&c,&d,&e,&w,&g,&h,&i)==9){ // boucle de recuperation des données du fichier 
        int age =a-h;
       
        if(rechercheAge(p,age)==NULL){
             p=insertChainonCroissant(age,p);
        }
        else{
            p=rechercheAge(p,age);
           if(e==1){
                    if(g==1){
                        p->nmb.conducteur.homme ++;
                }
                    else if(g==2){
                        p->nmb.conducteur.femme ++;
                }
                    else{   
                        p->nmb.conducteur.autre ++;
                } 
           }
           else if(e==2){
                    if(g==1){
                        p->nmb.passager.homme ++;
                }
                    else if(g==2){
                        p->nmb.passager.femme ++;
                }
                else{
                        p->nmb.passager.autre ++;
                }
                
           }
           else if(e==3){
                if(g==1){
                 p->nmb.pieton.homme ++;
            }
                else if(g==2){
                 p->nmb.pieton.femme ++;
            }
                else{
                 p->nmb.pieton.autre ++;
            }
        }

    }

}
return p;
}

void debug(Chainon *p){
    while(p!=NULL){
    printf("le  nombre d'homme pieton  est : %d \n",p->age);
    p=p->suivant;
   }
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

    Chainon *p=NULL;
    p=initialisation_Liste(p,f);
    Statistique_tranche_age(p);

    fclose(f);
    return 0;
}


// rappel makefile

//all: exec
// pour creer un point o pour le make file , commande : gcc -c main.c main.o 
// il faut le faire pour tout les fichier .c puis il faut faire l'executable
//gcc -o exec fonction_tri.o main.o etc ---> sert a faire le fichier executable a partir de nos point o  (ce sont des exemple de fonction )

// main.o : main.c main.h:
//          gcc -o main.o -c main.c
//fonction_tri.o :  fonction_tri.c tri.h
//                  gcc- o fonctio_tri.o -c fonction_tri.c
// etc pour tout les .o
// on doit le faire ensuite pour l'executable:
//exec:main.o fonction_tri.o
//     gcc *.o -o exec   ---> *.o veut dire tout les point o


//clean: 
//      rm exec
//      rm *.o
