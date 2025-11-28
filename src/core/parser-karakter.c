#include "../adt/include-all.h"
#include <stdio.h>

char ccParse;
boolean eopParse;
static FILE *pita;
static int retvalParse;

void STARTPARSE(char* filename) {
    pita = fopen(filename, "r");
    if (pita == NULL) {
        ccParse = MARKPARSE;
        eopParse = true;
        return;
    }

    int c = fgetc(pita);
    if (c == EOF) {
        ccParse = MARKPARSE;
        eopParse = true;
        fclose(pita);
        pita = NULL;
    } 
    else {
        ccParse = (char)c;
        eopParse = false;
    }
}

void ADVPARSE() {
    if (eopParse) return;

    int c = fgetc(pita);
    if (c == EOF) {
        ccParse = MARKPARSE;
        eopParse = true;
        if (pita != NULL) {
            fclose(pita);
            pita = NULL;
        }
    } 
    else {
        ccParse = (char)c;
        eopParse = false;
    }
}
