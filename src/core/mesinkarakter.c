#include "../adt/include-all.h"

char currentChar;
boolean EOP;

static FILE *pita;
static int retval;

void START() {
    pita = stdin;
    retval = fscanf(pita, "%c", &currentChar);
    if (retval == EOF) {
        EOP = true;
        currentChar = MARK;
    } 
    else {
        EOP = (currentChar == MARK);
    }
}
void ADV() {
    retval = fscanf(pita, "%c", &currentChar);
    if (retval == EOF) {
        EOP = true;
        currentChar = MARK;
    } 
    else {
        EOP = (currentChar == MARK);
    }
}