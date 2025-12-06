
#ifndef ADT_STRING_H
#define ADT_STRING_H
#define MAX_SIZE 256 // adjust later

typedef struct Data_string {
    char buffer[MAX_SIZE];
    int length;
} Data_string;

#include "mesinkata.h"

void  copy(Data_string* result, const char* str);

int string_strcmp(char* a,char* b);
// {
//     while( *a != '\0' && *b != '\0' ){
//         if( a < b ) return -1;
//         if( a > b ) return 1;
//     }
//     if( *a == *b ) return 0;
//     else if( *a == '\0' ) return -1;
//     else return 1;
// }
void string_copyStringToString(char *hasil, int maxLength, const char *sumber);

void string_concat(char *hasil, int maxLength, const char *sumber);

int dataString_strcmp(Data_string a, Word b);

int string_isalnum(char c);

char string_toLower(char c);

int string_length(char *str);

void string_copy(char *dest, const char *src);
#endif