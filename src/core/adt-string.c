#include "../adt/adt-string.h"

void copy(Data_string* result, const char* str) {
    int i = 0;
    
    while (str[i] != '\0' && i < MAX_SIZE - 1) {
        result->buffer[i] = str[i];
        i++;
    }
    
    result->buffer[i] = '\0';
    
    result->length = i;
}

int string_strcmp(char* a,char* b){
    while( *a != '\0' && *b != '\0' ){
        if( a < b ) return -1;
        if( a > b ) return 1;
    }
    if( *a == *b ) return 0;
    else if( *a == '\0' ) return -1;
    else return 1;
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

void string_intToStr(int n, char *buf) {
    int i = 0;
    int negatif = 0;

    if (n == 0) {
        buf[0] = '0';
        buf[1] = '\0';
        return;
    }

    if (n < 0) {
        negatif = 1;
        n = -n;
    }

    while (n > 0) {
        int angka = n % 10;
        buf[i++] = '0' + angka;
        n /= 10;
    }

    if (negatif) {
        buf[i++] = '-';
    }

    int mulai = 0;
    int akhir = i - 1;
    while (mulai < akhir) {
        char tmp = buf[mulai];
        buf[mulai] = buf[akhir];
        buf[akhir] = tmp;
        mulai++;
        akhir--;
    }

    buf[i] = '\0';
}
