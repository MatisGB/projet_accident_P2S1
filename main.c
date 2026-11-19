#include "projet.h" 


void vide_buffer(){
    while(getchar()!='\n');
}
int max(int a ,int b ){
    if(a>b){
        return a;
    }
    else{

        return b;
    }

    
}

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
    while(fscanf(f,"%d;%d;%d;%d;%d;%d;%d;%d;%d",&a,&b,&c,&d,&e,&w,&g,&h,&i)==9){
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

char affiche_annee(Annee donnee[]){
    int annee;
    char z;
    do{
    
    printf("de quelle année voulez-vous obtenir les statistique ? ");
   
    scanf("%d",&annee);
     vide_buffer();
    }while(annee<2005 || annee>2025);

    printf("- nombre d'accident totaux :%d \n -nombre des differents type de sévérité : \n indemne : %d \n tué : %d \n blesse grave : %d \n blesse leger : %d \n\n\n",donnee[annee-2005].accident,donnee[annee-2005].indemne,donnee[annee-2005].tue,donnee[annee-2005].blesse_grave,donnee[annee-2005].blesse_leger);
    
    do{
    printf("\nVoulez-vous consulter une autre année ?(repondez par O pour oui ou N pour non)\n");
   
    scanf("%c",&z);
     vide_buffer();
    }while(z!='O'&& z!='N');

    return z;
}


int main(int argc,char **argv){
    Annee donnee[TAILLE];
	if(argc!=3){
		printf("\n erreur dans le nombre d'argument \n");
		exit(1);
	}
	FILE *f= fopen(argv[2],"r");
	int a,b,c,d,e,w,g,h,i;
	char temp[1000];
	fgets(temp,999,f);
	/*while(fscanf(f,"%d;%d;%d;%d;%d;%d;%d;%d;%d",&a,&b,&c,&d,&e,&w,&g,&h,&i)==9){
	printf("%d",a);
	printf(" %d",b);
	printf(" %d",c);
    printf("%d",d);
	printf(" %d",e);
	printf(" %d",w);
    printf("%d",g);
	printf(" %d",h);
	printf(" %d",i);

	printf("\n");
	}
    */
    remplir_donnee(donnee,f);
    int z=affiche_annee(donnee);
    while (z== 'O'){
        z=affiche_annee(donnee);
    }
  
    printf("bonne journée !! \n ");

    
	fclose(f);
	return 0;
}
