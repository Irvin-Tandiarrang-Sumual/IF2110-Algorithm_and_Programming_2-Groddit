#include "../adt/include-all.h"

boolean endKataParse;
KataParse currentKataParse;
void IGNOREBLANKPARSE() {
/* Mengabaikan satu atau beberapa BLANK I.S.: ccParse sembarang
    F.S.: ccParse ≠ BLANK */
    /* Kamus Lokal */
    /* Algoritma */ while (ccParse == BLANK) {
    ADVPARSE();
    } /* ccParse != BLANK */
}

void STARTKATAPARSE(char* filename) {
    /* I.S.: ccParse sembarang
    F.S.: endKataParse = true, dan ccParse = MARKPARSE; atau endKataParse = false, currentKataParse adalah kata yang sudah
    diakuisisi,
    ccParse karakter pertama sesudah karakter terakhir kata */
    /* Kamus Lokal */
    /* Algoritma*/ 
    STARTPARSE(filename);
    IGNOREBLANKPARSE();
    if (ccParse == MARKPARSE) { 
        endKataParse = true;
    } 
    else /* ccParse != MARKPARSE */ {
        endKataParse = false;
        SALINKATAPARSE();
    }
}

void ADVKATAPARSE() {
/* I.S.: ccParse adalah karakter pertama kata yang akan diakuisisi
    F.S.: currentKataParse adalah kata terakhir yang sudah diakuisisi, ccParse adalah karakter pertama dari kata berikutnya,
    mungkin MARKPARSE
    Proses: Akuisisi kata menggunakan procedure salinKata */
    /* Kamus Lokal */
    /* Algoritma*/ 
    IGNOREBLANKPARSE();
    if (ccParse == MARKPARSE) {
        endKataParse = true; 
    } 
    else /* ccParse != MARKPARSE */ {
        SALINKATAPARSE();
    }
}

void SALINKATAPARSE() {
/* Mengakuisisi kata, menyimpan dalam currentKataParse
    I.S.: ccParse adalah karakter pertama dari kata F.S.: currentKataParse berisi kata yang sudah diakuisisi;
    ccParse = BLANK atau ccParse = MARKPARSE;
    ccParse adalah karakter sesudah karakter terakhir yang
    diakuisisi */ 
    /* Kamus Lokal */
    int i; 
    /* definisi */
    /* Algoritma*/ 
    i = 0; 
    /* inisialisasi */
    while ((ccParse != MARKPARSE) && (ccParse != BLANK)) {
        currentKataParse.buffer[i] = ccParse; 
        ADVPARSE();
        i++;
    } /* ccParse = MARKPARSE or ccParse = BLANK */
    currentKataParse.length = i;
}