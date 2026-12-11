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


