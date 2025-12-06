#include "../adt/include-all.h"

boolean EndWord;
Word currentWord;

void IgnoreBlanks(char blank) {
    while (currentChar == blank || currentChar == '\n' || currentChar == '\r' || currentChar == '\t'){
        ADV();
    }
}

void STARTWORD(char blank){
    START();
    IgnoreBlanks(blank);
    if (currentChar == MARK)
    {
        EndWord = true;
    }
    else
    {
        EndWord = false;
        CopyWord(blank);
    }
}

void ADVWORD(char blank){
    IgnoreBlanks(blank);
    if (currentChar == MARK)
    {
        EndWord = true;
    }
    else
    {
        EndWord = false;
        CopyWord(blank);
        IgnoreBlanks(blank);
    }
}

void CopyWord(char blank){
    currentWord.Length = 0;
    while (currentChar != blank && currentChar != MARK && currentChar != '\n' && currentChar != '\r' && currentChar != '\t')
    {
        if (currentWord.Length < NMax){ 
            currentWord.TabWord[currentWord.Length++] = currentChar;
            ADV();
        }
        else
            break;
    }
    currentWord.TabWord[currentWord.Length] = '\0';
}

boolean IsWordEqual(Word W, char *str) {
    int i = 0;
    while (str[i] != '\0' && i < W.Length && W.TabWord[i] == str[i]) {
        i++;
    }
    return (i == W.Length && str[i] == '\0');
}

boolean charEqualInsensitive(char a, char b) {
    if (a >= 'A' && a <= 'Z') a = a + ('a' - 'A');
    if (b >= 'A' && b <= 'Z') b = b + ('a' - 'A');
    return a == b;
}

boolean IsWordEqualInsensitive(Word W, char *str) {
    int i = 0;
    while (str[i] != '\0' && i < W.Length && charEqualInsensitive(W.TabWord[i], str[i])) {
        i++;
    }
    return (i == W.Length && str[i] == '\0');
}

boolean IsAllDigit(Word W) {
    if (W.Length == 0) return false;
    for (int i = 0; i < W.Length; i++) {
        if (W.TabWord[i] < '0' || W.TabWord[i] > '9') return false;
    }
    return true;
}

int WordToInt(Word W, boolean *valid) {
    int result = 0;
    *valid = IsAllDigit(W);
    if (!(*valid)) return 0;

    for (int i = 0; i < W.Length; i++) {
        result = result * 10 + (W.TabWord[i] - '0');
    }
    return result;
}

void WordToString(Word W, char *s) {
    for (int i = 0; i < W.Length; i++) {
        s[i] = W.TabWord[i];
    }
    s[W.Length] = '\0';
}

void PrintWord(Word W) {
    for (int i = 0; i < W.Length; i++) {
        putchar(W.TabWord[i]);
    }
}

void InputToDataString(Data_string *output) {
    output->length = 0;

    while (currentChar !=  MARK) {
        
        if (currentChar == '\n' || currentChar == '\r') {
            ADV();
            continue;
        }

        if (output->length < MAX_SIZE - 1) {
            output->buffer[output->length] = currentChar;
            output->length++;
        }

        ADV();
    }

    output->buffer[output->length] = '\0';
}