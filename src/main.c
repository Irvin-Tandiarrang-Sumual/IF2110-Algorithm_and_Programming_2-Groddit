// #include "main.h"
// #include "adt/include-all.h"

// List listComment = NULL;
// List listSocial = NULL;
// List listSubgroddit = NULL;
// List listVoting = NULL;
// List listPost = NULL;
// List listUser = NULL;

// boolean loggedIn = false;
// int userCount = 0;
// User *curUser = NULL;

// typedef enum CommandType {
//     PERINTAH_INVALID = 0,

//     PERINTAH_REGISTER,
//     PERINTAH_LOGIN,
//     PERINTAH_LOGOUT,
//     PERINTAH_QUIT,

//     PERINTAH_PROFILE,

//     PERINTAH_POST,
//     PERINTAH_VIEW_POST,
//     PERINTAH_DELETE_POST,

//     PERINTAH_CREATE_SUBGRODDIT,
//     PERINTAH_VIEW_SUBGRODDIT,

//     PERINTAH_COMMENT,
//     PERINTAH_DELETE_COMMENT,

//     PERINTAH_UPVOTE_POST,
//     PERINTAH_DOWNVOTE_POST,
//     PERINTAH_UNDO_VOTE_POST,

//     PERINTAH_UPVOTE_COMMENT,
//     PERINTAH_DOWNVOTE_COMMENT,
//     PERINTAH_UNDO_VOTE_COMMENT,

//     PERINTAH_FOLLOW,
//     PERINTAH_UNFOLLOW,
//     PERINTAH_FOLLOWERS,
//     PERINTAH_FOLLOWING,

//     PERINTAH_SAVE,
//     PERINTAH_LOAD,

//     PERINTAH_SHOW_FEED,

//     PERINTAH_TRENDING,

//     PERINTAH_SEARCH_USER,
//     PERINTAH_SEARCH_POST,
//     PERINTAH_SEARCH_SUBGRODDIT,

//     PERINTAH_FRIEND_RECOMMENDATION

// } CommandType;

// typedef struct CommandInput {
//     CommandType type;
//     char data[NMax];
//     int pos;
// } CommandInput;

// CommandInput takeCommand() {
//     CommandInput cmd;
//     cmd.type = PERINTAH_INVALID;
//     cmd.data[0] = '\0';
//     cmd.pos = 0;

//     STARTWORD(' ');

//     if (IsWordEqual(currentWord, "REGISTER")) {
//         cmd.type = PERINTAH_REGISTER;
//     }
//     else if (IsWordEqual(currentWord, "LOGIN")) {
//         cmd.type = PERINTAH_LOGIN;
//     }
//     else if (IsWordEqual(currentWord, "LOGOUT")) {
//         cmd.type = PERINTAH_LOGOUT;
//     }
//     else if (IsWordEqual(currentWord, "QUIT")) {
//         cmd.type = PERINTAH_QUIT;
//     }
//     else if (IsWordEqual(currentWord, "PROFILE")) {
//         cmd.type = PERINTAH_PROFILE;
//     }
//     else if (IsWordEqual(currentWord, "POST")) {
//         cmd.type = PERINTAH_POST;
//     }
//     else if (IsWordEqual(currentWord, "VIEW_POST")) {
//         cmd.type = PERINTAH_VIEW_POST;
//     }
//     else if (IsWordEqual(currentWord, "DELETE_POST")) {
//         cmd.type = PERINTAH_DELETE_POST;
//     }
//     else if (IsWordEqual(currentWord, "CREATE_SUBGRODDIT")) {
//         cmd.type = PERINTAH_CREATE_SUBGRODDIT;
//     }
//     else if (IsWordEqual(currentWord, "VIEW_SUBGRODDIT")) {
//         cmd.type = PERINTAH_VIEW_SUBGRODDIT;
//     }
//     else if (IsWordEqual(currentWord, "COMMENT")) {
//         cmd.type = PERINTAH_COMMENT;
//     }
//     else if (IsWordEqual(currentWord, "DELETE_COMMENT")) {
//         cmd.type = PERINTAH_DELETE_COMMENT;
//     }
//     else if (IsWordEqual(currentWord, "UPVOTE_POST")) {
//         cmd.type = PERINTAH_UPVOTE_POST;
//     }
//     else if (IsWordEqual(currentWord, "DOWNVOTE_POST")) {
//         cmd.type = PERINTAH_DOWNVOTE_POST;
//     }
//     else if (IsWordEqual(currentWord, "UNDO_VOTE_POST")) {
//         cmd.type = PERINTAH_UNDO_VOTE_POST;
//     }
//     else if (IsWordEqual(currentWord, "UPVOTE_COMMENT")) {
//         cmd.type = PERINTAH_UPVOTE_COMMENT;
//     }
//     else if (IsWordEqual(currentWord, "DOWNVOTE_COMMENT")) {
//         cmd.type = PERINTAH_DOWNVOTE_COMMENT;
//     }
//     else if (IsWordEqual(currentWord, "UNDO_VOTE_COMMENT")) {
//         cmd.type = PERINTAH_UNDO_VOTE_COMMENT;
//     }
//     else if (IsWordEqual(currentWord, "FOLLOW")) {
//         cmd.type = PERINTAH_FOLLOW;
//     }
//     else if (IsWordEqual(currentWord, "UNFOLLOW")) {
//         cmd.type = PERINTAH_UNFOLLOW;
//     }
//     else if (IsWordEqual(currentWord, "FOLLOWERS")) {
//         cmd.type = PERINTAH_FOLLOWERS;
//     }
//     else if (IsWordEqual(currentWord, "FOLLOWING")) {
//         cmd.type = PERINTAH_FOLLOWING;
//     }
//     else if (IsWordEqual(currentWord, "SAVE")) {
//         cmd.type = PERINTAH_SAVE;
//     }
//     else if (IsWordEqual(currentWord, "LOAD")) {
//         cmd.type = PERINTAH_LOAD;
//     }
//     else if (IsWordEqual(currentWord, "SHOW_FEED")) {
//         cmd.type = PERINTAH_SHOW_FEED;
//     }
//     else if (IsWordEqual(currentWord, "TRENDING")) {
//         cmd.type = PERINTAH_TRENDING;
//     }
//     else if (IsWordEqual(currentWord, "SEARCH_USER")) {
//         cmd.type = PERINTAH_SEARCH_USER;
//     }
//     else if (IsWordEqual(currentWord, "SEARCH_POST")) {
//         cmd.type = PERINTAH_SEARCH_POST;
//     }
//     else if (IsWordEqual(currentWord, "SEARCH_SUBGRODDIT")) {
//         cmd.type = PERINTAH_SEARCH_SUBGRODDIT;
//     }
//     else if (IsWordEqual(currentWord, "FRIEND_RECOMMENDATION")) {
//         cmd.type = PERINTAH_FRIEND_RECOMMENDATION;
//     }
//     else {
//         cmd.type = PERINTAH_INVALID;
//     }

//     int i = 0;
//     int pertama = 1;

//     ADVWORD(' ');

//     while (!EndWord && i < 255) {
//         if (!pertama && i < 255) {
//             cmd.data[i++] = ' ';
//         } 
//         else {
//             pertama = 0;
//         }

//         for (int j = 0; j < currentWord.Length && i < NMax; j++) {
//             cmd.data[i++] = currentWord.TabWord[j];
//         }

//         ADVWORD(' ');
//     }

//     cmd.data[i] = '\0';

//     return cmd;
// }

// int parseInteger(CommandInput *cmd) {
//     Word kata;
//     kata.Length = 0;

//     int i = cmd->pos;

//     while (cmd->data[i] == ' ' || cmd->data[i] == '\t') {
//         i++;
//     }

//     while (cmd->data[i] != '\0' &&
//            cmd->data[i] != ' ' &&
//            cmd->data[i] != '\t' &&
//            cmd->data[i] != ';' &&
//            kata.Length < NMax) {
//         kata.TabWord[kata.Length++] = cmd->data[i];
//         i++;
//     }

//     cmd->pos = i;

//     boolean valid;

//     int hasil = WordToInt(kata, &valid);

//     if (valid) {
//         return hasil;
//     }
//     else {
//         printf("INPUT TIDAK VALID, MOHON MASUKKAN INTEGER");
//         return -1;
//     }
// }

// void parseString(CommandInput *cmd, char hasil[NMax]) {
//     Word kata;
//     kata.Length = 0;

//     int i = cmd->pos;

//     while (cmd->data[i] == ' ' || cmd->data[i] == '\t') {
//         i++;
//     }

//     if (cmd->data[i] == '"') {
//         i++;

//         while (cmd->data[i] != '\0' && cmd->data[i] != '"' && cmd->data[i] != ';' && kata.Length < NMax) {
//             kata.TabWord[kata.Length++] = cmd->data[i];
//             i++;
//         }

//         if (cmd->data[i] == '"') {
//             i++;
//         }
//     } 
//     else {
//         while (cmd->data[i] != '\0' && cmd->data[i] != ' ' && cmd->data[i] != '\t' && cmd->data[i] != ';' && kata.Length < NMax) {
//             kata.TabWord[kata.Length++] = cmd->data[i];
//             i++;
//         }
//     }

//     cmd->pos = i;

//     WordToString(kata, hasil);
// }



// int main() {
//     printf("SELAMAT DATANG DI GRODDIT\n");
//     printf("TEKAN HELP JIKA BUTUH BANTUAN\n");

//     boolean running = true;

//     while (running) {
//         printf(">>> ");

//         CommandInput input = takeCommand();
        

//         if (input.type == PERINTAH_REGISTER) {
//             printf("do REGISTER\n");
//         }
//         else if (input.type == PERINTAH_LOGIN) {
//             printf("do LOGIN\n");
//         }
//         else if (input.type == PERINTAH_LOGOUT) {
//             printf("do LOGOUT\n");
//         }
//         else if (input.type == PERINTAH_QUIT) {
//             printf("do QUIT\n");
//             running = false;
//         }
//         else if (input.type == PERINTAH_PROFILE) {
//             printf("do PROFILE\n");
//         }
//         else if (input.type == PERINTAH_POST) {
//             printf("do POST\n");
//         }
//         else if (input.type == PERINTAH_VIEW_POST) {
//             printf("do VIEW_POST\n");
//         }
//         else if (input.type == PERINTAH_DELETE_POST) {
//             printf("do DELETE_POST\n");
//         }
//         else if (input.type == PERINTAH_CREATE_SUBGRODDIT) {
//             printf("do CREATE_SUBGRODDIT\n");
//         }
//         else if (input.type == PERINTAH_VIEW_SUBGRODDIT) {
//             printf("do VIEW_SUBGRODDIT\n");
//         }
//         else if (input.type == PERINTAH_COMMENT) {
//             printf("do COMMENT\n");
//         }
//         else if (input.type == PERINTAH_DELETE_COMMENT) {
//             printf("do DELETE_COMMENT\n");
//         }
//         else if (input.type == PERINTAH_UPVOTE_POST) {
//             printf("do UPVOTE_POST\n");
//         }
//         else if (input.type == PERINTAH_DOWNVOTE_POST) {
//             printf("do DOWNVOTE_POST\n");
//         }
//         else if (input.type == PERINTAH_UNDO_VOTE_POST) {
//             printf("do UNDO_VOTE_POST\n");
//         }
//         else if (input.type == PERINTAH_UPVOTE_COMMENT) {
//             printf("do UPVOTE_COMMENT\n");
//         }
//         else if (input.type == PERINTAH_DOWNVOTE_COMMENT) {
//             printf("do DOWNVOTE_COMMENT\n");
//         }
//         else if (input.type == PERINTAH_UNDO_VOTE_COMMENT) {
//             printf("do UNDO_VOTE_COMMENT\n");
//         }
//         else if (input.type == PERINTAH_FOLLOW) {
//             printf("do FOLLOW\n");
//         }
//         else if (input.type == PERINTAH_UNFOLLOW) {
//             printf("do UNFOLLOW\n");
//         }
//         else if (input.type == PERINTAH_FOLLOWERS) {
//             printf("do FOLLOWERS\n");
//         }
//         else if (input.type == PERINTAH_FOLLOWING) {
//             printf("do FOLLOWING\n");
//         }
//         else if (input.type == PERINTAH_SAVE) {
//             SAVE();
//         }
//         else if (input.type == PERINTAH_LOAD) {
//             LOAD();
//         }
//         else if (input.type == PERINTAH_SHOW_FEED) {
//             printf("do SHOW_FEED\n");
//         }
//         else if (input.type == PERINTAH_TRENDING) {
//             printf("do TRENDING\n");
//         }
//         else if (input.type == PERINTAH_SEARCH_USER) {
//             printf("do SEARCH_USER\n");
//         }
//         else if (input.type == PERINTAH_SEARCH_POST) {
//             printf("do SEARCH_POST\n");
//         }
//         else if (input.type == PERINTAH_SEARCH_SUBGRODDIT) {
//             printf("do SEARCH_SUBGRODDIT\n");
//         }
//         else if (input.type == PERINTAH_FRIEND_RECOMMENDATION) {
//             printf("do FRIEND_RECOMMENDATION\n");
//         }
//         else {
//             printf("command invalid\n");
//         }
//     }

//     return 0;
// }

#include "main.h"
#include "adt/include-all.h"

List listComment    = NULL;
List listSocial     = NULL;
List listSubgroddit = NULL;
List listVoting     = NULL;
List listPost       = NULL;
List listUser       = NULL;

boolean loggedIn = false;
int userCount = 0;
User *curUser = NULL;

boolean encryptEnabled = false;
boolean hashingEnabled = false;

void invalidFunction(char* errorMsg) {
    printf("%s", errorMsg);
    while (!EndWord) {
        ADVWORD(' ');
    }
}



int main() {
    initSecurity();

    printf("SELAMAT DATANG DI GRODDIT\n");
    printf("TEKAN HELP JIKA BUTUH BANTUAN\n");

    boolean running = true;

    while (running) {
        printf(">>> ");

        STARTWORD(' ');

        if (EndWord) {
            continue;
        }

        if (IsWordEqual(currentWord, "REGISTER")) {
            handle_register();
        }
        else if (IsWordEqual(currentWord, "LOGIN")) {
            handle_login();
        }
        else if (IsWordEqual(currentWord, "LOGOUT")) {
            handle_logout();
        }
        else if (IsWordEqual(currentWord, "QUIT")) {
            handle_quit();
            running = false;
        }
        else if (IsWordEqual(currentWord, "PROFILE")) {
            if (!loggedIn) {
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
            }
            else {
                handle_profile();
            }
        }
        else if (IsWordEqual(currentWord, "POST")) {
            if (!loggedIn) {
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
            }
            else {
                handle_post();
            }
        }
        else if (IsWordEqual(currentWord, "VIEW_POST")) {
            if (!loggedIn) {
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
            }
            else {
                handle_view_post();
            }
        }
        else if (IsWordEqual(currentWord, "DELETE_POST")) {
            if (!loggedIn) {
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
            }
            else {
                handle_delete_post();
            }
        }
        else if (IsWordEqual(currentWord, "CREATE_SUBGRODDIT")) {
            if (!loggedIn) {
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
            }
            else {
                printf("do CREATE_SUBGRODDIT\n");
            }
        }
        else if (IsWordEqual(currentWord, "VIEW_SUBGRODDIT")) {
            if (!loggedIn) {
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
            }
            else {
                printf("do VIEW_SUBGRODDIT\n");
            }
        }
        else if (IsWordEqual(currentWord, "COMMENT")) {
            if (!loggedIn) {
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
            }
            else {
                printf("do COMMENT\n");
            }
        }
        else if (IsWordEqual(currentWord, "DELETE_COMMENT")) {
            if (!loggedIn) {
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
            }
            else {
                printf("do DELETE_COMMENT\n");
            }
        }
        else if (IsWordEqual(currentWord, "UPVOTE_POST")) {
            if (!loggedIn) {
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
            }
            else {
                handle_upvote_post();
            }
        }
        else if (IsWordEqual(currentWord, "DOWNVOTE_POST")) {
            if (!loggedIn) {
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
            }
            else {
                handle_downvote_post();
            }
        }
        else if (IsWordEqual(currentWord, "UNDO_VOTE_POST")) {
            if (!loggedIn) {
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
            }
            else {
                printf("do UNDO_VOTE_POST\n");
            }
        }
        else if (IsWordEqual(currentWord, "UPVOTE_COMMENT")) {
            if (!loggedIn) {
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
            }
            else {
                handle_upvote_comment();
            }
        }
        else if (IsWordEqual(currentWord, "DOWNVOTE_COMMENT")) {
            if (!loggedIn) {
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
            }
            else {
                handle_downvote_comment();
            }
        }
        else if (IsWordEqual(currentWord, "UNDO_VOTE_COMMENT")) {
            if (!loggedIn) {
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
            }
            else {
                printf("do UNDO_VOTE_COMMENT\n");
            }
        }
        else if (IsWordEqual(currentWord, "FOLLOW")) {
            if (!loggedIn) {
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
            }
            else {
                printf("do FOLLOW\n");
            }
        }
        else if (IsWordEqual(currentWord, "UNFOLLOW")) {
            if (!loggedIn) {
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
            }
            else {
                printf("do UNFOLLOW\n");
            }
        }
        else if (IsWordEqual(currentWord, "FOLLOWERS")) {
            if (!loggedIn) {
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
            }
            else {
                printf("do FOLLOWERS\n");
            }
        }
        else if (IsWordEqual(currentWord, "FOLLOWING")) {
            if (!loggedIn) {
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
            }
            else {
                printf("do FOLLOWING\n");
            }
        }
        else if (IsWordEqual(currentWord, "SAVE")) {
            SAVE();
        }
        else if (IsWordEqual(currentWord, "LOAD")) {
            LOAD();
        }
        else if (IsWordEqual(currentWord, "SHOW_FEED")) {
            if (!loggedIn) {
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
            }
            else {
                printf("do SHOW_FEED\n");
            }
        }
        else if (IsWordEqual(currentWord, "TRENDING")) {
            if (!loggedIn) {
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
            }
            else {
                printf("do TRENDING\n");
            }
        }
        else if (IsWordEqual(currentWord, "SEARCH_USER")) {
            if (!loggedIn) {
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
            }
            else {
                printf("do SEARCH_USER\n");
            }
        }
        else if (IsWordEqual(currentWord, "SEARCH_POST")) {
            if (!loggedIn) {
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
            }
            else {
                printf("do SEARCH_POST\n");
            }
        }
        else if (IsWordEqual(currentWord, "SEARCH_SUBGRODDIT")) {
            if (!loggedIn) {
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
            }
            else {
                printf("do SEARCH_SUBGRODDIT\n");
            }
        }
        else if (IsWordEqual(currentWord, "FRIEND_RECOMMENDATION")) {
            if (!loggedIn) {
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
            }
            else {
                printf("do FRIEND_RECOMMENDATION\n");
            }
        }
        else if (IsWordEqual(currentWord, "HELP")) {
            if (!loggedIn) {
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
            }
            else {
                printf("do HELP\n");
            }
        }
        else if (IsWordEqual(currentWord, "ENABLE_HASHING")) {
            handle_enable_hashing();
        }
        else if (IsWordEqual(currentWord, "ENABLE_ENCRYPTION")) {
            handle_enable_encryption();
        }
        else if (IsWordEqual(currentWord, "DISABLE_ENCRYPTION")) {
            handle_disable_encryption();
        }
        else {
            printf("command invalid\n");
        }
    }

    return 0;
}