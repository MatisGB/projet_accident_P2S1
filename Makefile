all: crashTech

main.o : main.c YearData.h AgeData.h CrashData.h 
          gcc -o main.o -c main.c

YearData.o : YearData.c YearData.h
          gcc -o YearData.o -c YearData.c

AgeData.o : AgeData.c AgeData.h
          gcc -o AgeData.o -c AgeData.c

CrashData.o : CrashData.c CrashData.h
          gcc -o CrashData.o -c CrashData.c

fonction_usuelle.o : fonction_usuelle.c CrashData.h
          gcc -o fonction_usuelle.o -c fonction_usuelle.c

crashTech: main.o YearData.o AgeData.o CrashData.o fonction_usuelle.o
          gcc *.o -o crashTech

clean: 
          rm crashTech
          rm *.o

//rappel makefile
//all: exec
// pour creer un point o pour le make file , commande : gcc -c main.c main.o 
// il faut le faire pour tout les fichier .c puis il faut faire l'executable
//gcc -o exec fonction_tri.o main.o etc ---> sert a faire le fichier executable a partir de nos point o  (ce sont des exemple de fonction )
// il faut mettre les .h car make prend en compte les derniere modification donc si on prend pas .h et qu on modifie les .h ca fera des erreurs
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
