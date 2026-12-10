#include "YearData.h"
#include "AgeData.h"
#include "CrashData.h"

int main(int argc, char **argv) {
    if (argc != 3) {
        printf("\nErreur dans le nombre d'arguments\n");
        exit(1);
    }

    FILE *f = fopen(argv[2], "r");
    if (f == NULL) {
        printf("Erreur ouverture fichier\n");
        exit(1);
    }

    char temp[1000]; // on skip la premiere ligne du fichier
    fgets(temp, 999, f);

    Chainon *p = NULL;
    p = initialisation_Liste(p, f);

    Statistique_tranche_age(p);

    fclose(f);
    libererListe(p);
    return 0;
}
