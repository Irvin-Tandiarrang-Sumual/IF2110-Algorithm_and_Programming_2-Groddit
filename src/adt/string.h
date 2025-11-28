
#ifndef STRING_H
#define STRING_H
#define MAX_SIZE 256 // adjust later
#include "include-all.h"
typedef struct String {
    char buffer[MAX_SIZE];
    int length;
} String;

void  copy(String* result, const char* str);

int strcmp(char* a,char* b);
// {
//     while( *a != '\0' && *b != '\0' ){
//         if( a < b ) return -1;
//         if( a > b ) return 1;
//     }
//     if( *a == *b ) return 0;
//     else if( *a == '\0' ) return -1;
//     else return 1;
// }

#endif