#ifndef MESINKATA_H
#define MESINKATA_H

#include "mesinkarakter.h"
#include "boolean.h"
#include "adt-string.h"
#define NMax 255
#define BLANK ' '

typedef struct
{
   char TabWord[NMax]; 
   int Length;
} Word;

extern boolean EndWord;
extern Word currentWord;

void IgnoreBlanks(char blank);
/* Mengabaikan satu atau beberapa BLANK
   I.S. : currentChar sembarang
   F.S. : currentChar ≠ BLANK atau currentChar = MARK */

void STARTWORD(char blank);
/* I.S. : currentChar sembarang
   F.S. : EndWord = true, dan currentChar = MARK;
          atau EndWord = false, currentWord adalah kata yang sudah diakuisisi,
          currentChar karakter pertama sesudah karakter terakhir kata */

void ADVWORD(char blank);
/* I.S. : currentChar adalah karakter pertama kata yang akan diakuisisi
   F.S. : currentWord adalah kata terakhir yang sudah diakuisisi,
          currentChar adalah karakter pertama dari kata berikutnya, mungkin MARK
          Jika currentChar = MARK, EndWord = true.
   Proses : Akuisisi kata menggunakan procedure SalinWord */

void CopyWord(char blank);
/* Mengakuisisi kata, menyimpan dalam currentWord
   I.S. : currentChar adalah karakter pertama dari kata
   F.S. : currentWord berisi kata yang sudah diakuisisi;
          currentChar = BLANK atau currentChar = MARK;
          currentChar adalah karakter sesudah karakter terakhir yang diakuisisi.
          Jika panjang kata melebihi NMax, maka sisa kata "dipotong" */

boolean IsWordEqual(Word W, char *str);
/* true jika W sama persis dengan string str (panjang & isi sama) */

boolean charEqualInsensitive(char a, char b);
// true jika char sama secara insensitive

boolean IsWordEqualInsensitive(Word W, char *str);
// true jika W sama persis dengan string r secara case insensitive

boolean IsAllDigit(Word W);
/* true jika semua karakter di W.TabWord[0..Length-1] adalah '0'..'9' */

int WordToInt(Word W, boolean *valid);
/* Mengubah Word jadi integer. *valid = false jika ada non-digit atau overflow sederhana. */

void WordToString(Word W, char *s);
/* Menyalin W ke s dan menambahkan '\0' di akhir. 
   Pastikan buffer s punya ukuran minimal W.Length + 1. */

void PrintWord(Word w);

void InputToDataString(Data_string *output);
// khusus ketika mau baca yang banyak ' ' nya
#endif