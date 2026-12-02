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
  //      printf("cyprien a raison \n ");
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

 Chainon *t=p;
     while(t!=NULL){
    printf("le  nombre d'homme pieton  est : %d \n",t->age);
    t=t->suivant;
   }

    fclose(f);
    return 0;
}
