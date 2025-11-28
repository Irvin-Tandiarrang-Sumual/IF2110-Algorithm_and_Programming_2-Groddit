#ifndef PARSER_KATA_H
#define PARSER_KATA_H

#include "include-all.h"
#define N_MAX 255
#define BLANKPARSE ','
typedef struct {
    char buffer[N_MAX];
    int length;
} KataParse;

/* State Mesin Kata */
extern boolean endKataParse;
extern KataParse currentKataParse;
void IGNOREBLANKPARSE();
/* Mengabaikan satu atau beberapa BLANK I.S.: cc sembarang
 F.S.: cc ≠ BLANK atau cc = MARK */
void STARTKATAPARSE(char* filename);
/* I.S.: cc sembarang F.S.: endKata = true, dan cc = MARK;
 atau endKata = false,
 currentKata adalah kata yang sudah diakuisisi,
 cc karakter pertama sesudah karakter terakhir kata */
void ADVKATAPARSE();
/* I.S.: cc adalah karakter pertama kata yang akan diakuisisi
 F.S.: currentKata adalah kata terakhir yang sudah diakuisisi,
 cc adalah karakter pertama dari kata berikutnya, mungkin MARK
 Proses: Akuisisi kata menggunakan procedure salinKata */
void SALINKATAPARSE();
/* Mengakuisisi kata, menyimpan dalam currentKata
 I.S.: cc adalah karakter pertama dari kata
 F.S.: currentKata berisi kata yang sudah diakuisisi;
 cc = BLANK atau cc = MARK;
 cc adalah karakter sesudah karakter terakhir yang diakuisisi */
 int kataToIntParse(KataParse k);
 void copyWordParse(Word* w, KataParse p);

#endif