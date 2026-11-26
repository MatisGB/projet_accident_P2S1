#include "AgeData.h"

Chainon * creationChainon(){
	Age x = constructeur_Etudiant();
	Chainon * n=malloc(sizeof(Chainon));
	if(n==NULL){
		exit(2);
	}
	n->a=x;
	n->suivant=NULL;
	return n;
}


int main(){



    return 0;
}
