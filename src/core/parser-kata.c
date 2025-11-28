#include "../adt/include-all.h"

boolean endKataParse;
KataParse currentKataParse;

void IGNOREBLANKPARSE() {
    while (ccParse == BLANKPARSE || ccParse == '\n' || ccParse == '\r' || ccParse == ' ') {
        ADVPARSE();
    }
}

void STARTKATAPARSE(char* filename) {
    STARTPARSE(filename);
    IGNOREBLANKPARSE();

    if (ccParse == MARKPARSE) {
        endKataParse = true;
    } 
    else {
        endKataParse = false;
        SALINKATAPARSE();
    }
}

void ADVKATAPARSE() {
    if (endKataParse) return;

    ADVPARSE();
    IGNOREBLANKPARSE();

    if (ccParse == MARKPARSE) {
        endKataParse = true;
    } 
    else {
        endKataParse = false;
        SALINKATAPARSE();
    }
}

void SALINKATAPARSE() {
    int i = 0;

    if (ccParse == '"') {
        ADVPARSE(); 

        while (ccParse != MARKPARSE && ccParse != '"') {

            if (i < N_MAX - 1) {
                currentKataParse.buffer[i] = ccParse;
                i++;
            }
            ADVPARSE();
        }

        if (ccParse == '"') {
            ADVPARSE();
        }
    } 
    else {
        while (ccParse != MARKPARSE && ccParse != BLANKPARSE && ccParse != '\n' && ccParse != '\r') {

            if (i < N_MAX - 1) {
                currentKataParse.buffer[i] = ccParse;
                i++;
            }
            ADVPARSE();
        }
    }

    currentKataParse.length = i;
}


int kataToIntParse(KataParse k) {
    int minus = 1;
    int i = 0;
    int akhir = 0;

    if (k.length > 0 && k.buffer[0] == '-') {
        minus = -1;
        i = 1;
    }

    for (int j = i ; j < k.length ; j++) {
        akhir = akhir * 10 + (k.buffer[j] - '0');
    }
    return minus * akhir;
}

void copyWordParse(Word* w, KataParse p) {
    w->Length = p.length;
    for (int i = 0 ; i < p.length ; i++) {
        w->TabWord[i] = p.buffer[i];
    }
    w->TabWord[w->Length] = '\0';
}
