#include<stdio.h>
#include<stdlib.h>
#include <string.h>

typedef struct arbre {
	int elmt;
	struct arbre * fg;
	struct arbre * fd;
	int eq;
}Arbre;

typedef Arbre* pArbre;
