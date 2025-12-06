#include <stdio.h>
#include <stdlib.h>
#include "../adt/content-moderation.h"
#include "../adt/parser-kata.h"
#include "../adt/adt-string.h"

List listBannedWords = NULL;
// #define USER(node)     ((User*)((node)->info))
// ((Data_string*)((p)->info))

boolean verifyWord(char* string) {
    Address p = listBannedWords;

    while (p != NULL) {
        if (string_strcmp(((Data_string*)((p)->info))->buffer, string) == 0) {
            return false;
        }
        p = p->next;
    }
    return true;
}

boolean verifyContent(List* bWord, Data_string string) {
    char buffer[255];

    int i = 0;
    int bufferLen = 0;
    boolean clean = true;

    while (true) {
        char curr = string.buffer[i];

        boolean isSpace = false;

        if (curr == ' ' || curr == '\n' || curr == '\t' || curr == '\r' || curr == '\0') {
            isSpace = true;
        }

        if (!isSpace) {
            if (bufferLen < 254) {
                buffer[bufferLen] = curr;
                bufferLen++;
            }
        }
        else {
            if (bufferLen > 0) {
                buffer[bufferLen] = '\0';

                if (!verifyWord(buffer)) {
                    clean = false;
                    Data_string* data = (Data_string*) malloc(sizeof(Data_string));
                    if (data != NULL) {
                        data->length = bufferLen;
                        for (int j = 0 ; j < bufferLen ; j++) {
                            data->buffer[j] = buffer[j];
                        }
                        data->buffer[bufferLen] = '\0';

                        push_back(bWord, data);
                        clean = false;
                    }
                }
                bufferLen = 0;
            }

            if (curr == '\0') {
                break;
            }
        }
        i++;
    }
    return clean;
}

void parseContentModerationConfig() {
    STARTKATAPARSE("config/contentModerationConfig.csv");

    while (!endKataParse) {
        Data_string* data = (Data_string*) malloc(sizeof(Data_string));

        if (data == NULL) {
            return;
        }

        for (int i = 0 ; i < currentKataParse.length ; i++) {
            data->buffer[i] = currentKataParse.buffer[i];
        }

        data->length = currentKataParse.length;

        data->buffer[data->length] = '\0';

        push_back(&listBannedWords, data);

        ADVKATAPARSE();
    }
}

void printModerated(List bWord, char* jenisKonten) {
    if (bWord == NULL) {
        return;
    }
    Address p = bWord;
    int first = true;

    printf("%s ditolak karena mengandung kata terlarang: ", jenisKonten);

    while (p != NULL) {
        if (!first) {
            printf(", ");
        }
        printf("\"");

        for (int i = 0 ; i < ((Data_string*)((p)->info))->length ; i++) {
            putchar(((Data_string*)((p)->info))->buffer[i]);
        }
        printf("\"");
        first = false;
        p = p->next;
    }

    printf(".\n");
}

