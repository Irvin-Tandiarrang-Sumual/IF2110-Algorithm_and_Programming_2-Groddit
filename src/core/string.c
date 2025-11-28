#include "../adt/string.h"

typedef struct String {
    char buffer[MAX_SIZE];
    int length;
} String;

void copy(String* result, const char* str) {
    int i = 0;
    
    while (str[i] != '\0' && i < MAX_SIZE - 1) {
        result->buffer[i] = str[i];
        i++;
    }
    
    result->buffer[i] = '\0';
    
    result->length = i;
}

int strcmp(char* a,char* b){
    while( *a != '\0' && *b != '\0' ){
        if( a < b ) return -1;
        if( a > b ) return 1;
    }
    if( *a == *b ) return 0;
    else if( *a == '\0' ) return -1;
    else return 1;
}