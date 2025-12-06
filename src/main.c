#include "main.h"
#include "adt/include-all.h"

List listComment    = NULL;
List listSocial     = NULL;
List listSubgroddit = NULL;
List listVoting     = NULL;
List listPost       = NULL;
List listUser       = NULL;

boolean initLoad = true;

boolean loggedIn = false;
int userCount = 0;
User *curUser = NULL;

boolean encryptEnabled = false;
boolean hashingEnabled = false;

int subItr = 0;

Trie trie[3] = {0};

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

    while (initLoad) {
        LOAD();
    }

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
                handle_create_subgroddit();
            }
        }
        else if (IsWordEqual(currentWord, "VIEW_SUBGRODDIT")) {
            if (!loggedIn) {
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
            }
            else {
                handle_view_subgroddit();
            }
        }
        else if (IsWordEqual(currentWord, "COMMENT")) {
            if (!loggedIn) {
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
            }
            else {
                handle_comment();
            }
        }
        else if (IsWordEqual(currentWord, "DELETE_COMMENT")) {
            if (!loggedIn) {
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
            }
            else {
                handle_delete_comment();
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
                handle_undo_vote_post();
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
                handle_undo_vote_comment();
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