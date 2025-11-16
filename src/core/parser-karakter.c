#include "../adt/include-all.h"

char ccParse;
boolean eopParse;
static FILE *pita;
static int retvalParse;

void STARTPARSE(char* filename) {
    /* Mesin siap dioperasikan. Pita disiapkan ... */
    /* Algoritma */
    pita = fopen(filename,"r"); 
    ADVPARSE();
}

void ADVPARSE() {
    /* Pita dimajukan satu karakter. ... */
    /* Algoritma */ 
    retvalParse = fscanf(pita,"%c",&ccParse);
    eopParse = (ccParse == MARKPARSE);
    if (eopParse) {
    fclose(pita);
    }
}