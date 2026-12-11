#include "YearData.h" 

// focntion qui sert à supprimer les caractères restants dans le tampon d'entrée afin qu'ils ne perturbent pas les lectures suivantes

void vide_buffer(){  
    while(getchar()!='\n');
}


// fonction qui intialise le tableau et qui implemente le tableau en fonction de la gravitée de l'accident et de son année 

void remplir_donnee(Annee tab[],FILE * f){ 
     int annee;
     int maximum=0;
    int a,b,c,d,e,w,g,h,i;
    for(int i=0;i<20;i++){
    tab[i].accident=0 ;
    tab[i].indemne=0 ;
    tab[i].tue=0 ;
    tab[i].blesse_grave=0 ;
    tab[i].blesse_leger=0 ;
    }
    while(fscanf(f,"%d;%d;%d;%d;%d;%d;%d;%d;%d",&a,&b,&c,&d,&e,&w,&g,&h,&i)==9){ // boucle de recuperation des données du fichier 
        annee=a;
        if(w==1){
            tab[annee-2005].indemne ++ ;
        }
        else if(w==2){
            tab[annee-2005].tue ++ ;
        }
        else if(w==3){
            tab[annee-2005].blesse_grave ++ ;
        }
        else if(w==4){
            tab[annee-2005].blesse_leger ++ ;
        }
    
       if(tab[annee-2005].accident<b){
        tab[annee-2005].accident=b;
       }

    }
   

}

 // fonction qui demande à l'utilisateur quelles statistiques il souhaite obtenir et qui les affiche

char affiche_annee(Annee donnee[]){
    int annee=0;
    char rep='0';
    printf("\n ~-~-~-~-~- BONJOUR ! ~-~-~-~-~-");
    printf("\n\nGrâce à ce programme, vous allez pouvoir voir, pour une année donnée, les statistiques de tous les accidents de la route de cette année. \n\nNous allons vous donnez les statistiques suivantes : \n\t~ nombre total de personnes ressorties indemne de ces accidents. \n\t~ nombre total de personnes mortes dans ces accidents. \n\t~ nombre total de personnes ressorties avec des blessures graves de ces accidents. \n\t~ nombre total de personnes ressorties avec des blessures legères de ces accidents.\n \n");
    
    do{
    printf("De quelle année voulez-vous obtenir les statistique ? ");
    if (scanf(" %d", &annee) != 1) {
            vide_buffer();
            annee = 0;
        } else if (getchar() != '\n') {
            vide_buffer();
            annee = 0;
        }
    }while(annee<2005 || annee>2024);
    
    printf(" \n ~-~-~-~-~- année %d ~-~-~-~-~-\n\n", annee);
    printf("- nombre d'accident totaux :%d \n- nombre des differents type de sévérité : \n \t indemne : %d \n \t tué : %d \n \t blesse grave : %d \n \t blesse leger : %d \n",donnee[annee-2005].accident,donnee[annee-2005].indemne,donnee[annee-2005].tue,donnee[annee-2005].blesse_grave,donnee[annee-2005].blesse_leger);
    
    printf(" \n ~-~-~-~-~-~-~-~-~-~-~-~-~-~-~-\n\n");
    do{
    printf("\nVoulez-vous consulter une autre année ?(repondez par O pour oui ou N pour non)\n");
  
    if (scanf(" %c", &rep) != 1) {
            vide_buffer();
            rep = '0';
        } else if (getchar() != '\n') {
            vide_buffer();
            rep = '0';
        }

    }while(rep!='O' && rep!='N' && rep!='o' && rep!= 'n');

    return rep;
}


/*int main(int argc,char **argv){
    Annee donnee[TAILLE];
	if(argc!=3){
		printf("\n erreur dans le nombre d'argument \n");
		exit(1);
	}
	FILE *f= fopen(argv[2],"r");
	if(f==NULL){
		printf("Erreur ouverture fichier \n");
		exit(1);
		
	}
	
	char temp[1000];
	fgets(temp,999,f);
    	
    remplir_donnee(donnee,f);
   char z=affiche_annee(donnee);
    while (z== 'O'|| z=='o'){
        z=affiche_annee(donnee);
    }
    printf(" ~-~-~-~-~-~-~-~-~-~-~-~-~-~-~-\n\n");	
    printf("bonne journée !! \n\n");

    
	fclose(f);
	return 0;
}*/
