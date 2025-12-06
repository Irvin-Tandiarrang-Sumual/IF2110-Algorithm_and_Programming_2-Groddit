#ifndef CONTENT_MODERATION_H
#define CONTENT_MODERATION_H

#include "linked-list.h"
#include "adt-string.h"
#include "boolean.h"

boolean verifyWord(char* string);

boolean verifyContent(List* bWord, Data_string string);

void parseContentModerationConfig();

void printModerated(List bWord, char* jenisKonten);

#endif