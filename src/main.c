#include "main.h"
#include "adt/graph.h"
#include "adt/mesinkata.h"
#include "adt/commands.h"
#include "adt/string.h"

Trie* advSearch;

int main(){
    // TODO : LOAD
    boolean loggedIn = false, found;
    while(true){
        found = false;
        STARTWORD();
        process_command(&loggedIn);
        
        for(int i = 0; i < NUM_COMMANDS ; i++){
            if( strcmp(currentWord.TabWord,commands[i].name) ){
                commands[i].handler();
                found = true;
                break;
            }
        }
        
        if( !found ){
            printf("Command : %s tidak ditemukan\n", currentWord.TabWord);
        }
    }
}