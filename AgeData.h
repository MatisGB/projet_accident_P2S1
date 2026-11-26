#include <stdio.h>
#include <stdlib.h>


typedef struct{
    int genre;
    int usager;
}Age;



typedef struct chainon{
    Age a;
    struct chainon *suivant;
}Chainon;
