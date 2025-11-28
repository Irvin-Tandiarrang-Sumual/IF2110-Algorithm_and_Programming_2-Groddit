#include "../adt/string.h"

typedef struct String {
    char buffer[MAX_SIZE];
    int length;
} String;

void  copy(String* result,const String* str) {
    for (int i = 0; i < str->length; i++) {
        result->buffer[i] = str->buffer[i];
    }
    result->buffer[str->length] = '\0';
    result->length = str->length;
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