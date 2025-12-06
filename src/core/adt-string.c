#include "../adt/adt-string.h"
#include "../adt/mesinkata.h"

void copy(Data_string* result, const char* str) {
    int i = 0;
    
    while (str[i] != '\0' && i < MAX_SIZE - 1) {
        result->buffer[i] = str[i];
        i++;
    }
    
    result->buffer[i] = '\0';
    
    result->length = i;
}

int string_strcmp(char* a, char* b) {
    while (*a != '\0' && *b != '\0') {
        if (*a < *b) {
            return -1;
        }
        if (*a > *b) {
            return 1;
        }
        a++;
        b++;
    }

    if (*a == *b) {
        return 0;
    }
    else if (*a == '\0') {
        return -1;
    }
    else {
        return 1;
    }
}


// maxlength termasuk \0, jadi hitungnya len + 1
void string_copyStringToString(char *hasil, int maxLength, const char *sumber) {
    int i = 0;
    while (i < maxLength - 1 && sumber[i] != '\0') {
        hasil[i] = sumber[i];
        i++;
    }
    hasil[i] = '\0';
}

void string_concat(char *hasil, int maxLength, const char *sumber) {
    int i = 0;
    while (i < maxLength - 1 && hasil[i] != '\0') {
        i++;
    }

    int j = 0;
    while (i < maxLength - 1 && sumber[j] != '\0') {
        hasil[i] = sumber[j];
        i++;
        j++;
    }
    hasil[i] = '\0';
}


int dataString_strcmp(Data_string a, Word b){
    if( a.length != b.Length ) return 0;
    for(int i = 0 ; i < a.length ; i++){
        if( a.buffer[i] != b.TabWord[i] ) return 0;
    }
    return 1;
}

int string_isalnum(char c){
    return (c >= '0' && c <= '9') ||  // Cek angka 0-9
           (c >= 'A' && c <= 'Z') ||  // Cek Huruf Besar A-Z
           (c >= 'a' && c <= 'z');    // Cek Huruf Kecil a-z
}

char string_toLower(char c) {
    if (c >= 'A' && c <= 'Z') {
        return c + 32;
    }
    return c;
}

int string_length(char *str) {
    int len = 0;
    while (str[len] != '\0') {
        len++;
    }
    return len;
}

void string_copy(char *dest, const char *src) {
    int i = 0;
    while (src[i] != '\0') {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}