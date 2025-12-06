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

Heap heapPostAsc = { .data = NULL, .count = 0, .capacity = 0 };
Heap heapPostDes = { .data = NULL, .count = 0, .capacity = 0 };

void invalidFunction(char* errorMsg) {
    printf("%s", errorMsg);
    while (!EndWord) {
        ADVWORD(' ');
    }
}



int main() {
    initSecurity();
    parseContentModerationConfig();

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

        if (IsWordEqualInsensitive(currentWord, "REGISTER")) {
            handle_register();
        }
        else if (IsWordEqualInsensitive(currentWord, "LOGIN")) {
            handle_login();
        }
        else if (IsWordEqualInsensitive(currentWord, "LOGOUT")) {
            handle_logout();
        }
        else if (IsWordEqualInsensitive(currentWord, "QUIT")) {
            handle_quit();
            running = false;
        }
        else if (IsWordEqualInsensitive(currentWord, "PROFILE")) {
            if (!loggedIn) {
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
            }
            else {
                handle_profile();
            }
        }
        else if (IsWordEqualInsensitive(currentWord, "POST")) {
            if (!loggedIn) {
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
            }
            else {
                handle_post();
            }
        }
        else if (IsWordEqualInsensitive(currentWord, "VIEW_POST")) {
            if (!loggedIn) {
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
            }
            else {
                handle_view_post();
            }
        }
        else if (IsWordEqualInsensitive(currentWord, "DELETE_POST")) {
            if (!loggedIn) {
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
            }
            else {
                handle_delete_post();
            }
        }
        else if (IsWordEqualInsensitive(currentWord, "CREATE_SUBGRODDIT")) {
            if (!loggedIn) {
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
            }
            else {
                handle_create_subgroddit();
            }
        }
        else if (IsWordEqualInsensitive(currentWord, "VIEW_SUBGRODDIT")) {
            if (!loggedIn) {
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
            }
            else {
                handle_view_subgroddit();
            }
        }
        else if (IsWordEqualInsensitive(currentWord, "COMMENT")) {
            if (!loggedIn) {
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
            }
            else {
                handle_comment();
            }
        }
        else if (IsWordEqualInsensitive(currentWord, "DELETE_COMMENT")) {
            if (!loggedIn) {
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
            }
            else {
                handle_delete_comment();
            }
        }
        else if (IsWordEqualInsensitive(currentWord, "UPVOTE_POST")) {
            if (!loggedIn) {
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
            }
            else {
                handle_upvote_post();
            }
        }
        else if (IsWordEqualInsensitive(currentWord, "DOWNVOTE_POST")) {
            if (!loggedIn) {
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
            }
            else {
                handle_downvote_post();
            }
        }
        else if (IsWordEqualInsensitive(currentWord, "UNDO_VOTE_POST")) {
            if (!loggedIn) {
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
            }
            else {
                handle_undo_vote_post();
            }
        }
        else if (IsWordEqualInsensitive(currentWord, "UPVOTE_COMMENT")) {
            if (!loggedIn) {
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
            }
            else {
                handle_upvote_comment();
            }
        }
        else if (IsWordEqualInsensitive(currentWord, "DOWNVOTE_COMMENT")) {
            if (!loggedIn) {
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
            }
            else {
                handle_downvote_comment();
            }
        }
        else if (IsWordEqualInsensitive(currentWord, "UNDO_VOTE_COMMENT")) {
            if (!loggedIn) {
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
            }
            else {
                handle_undo_vote_comment();
            }
        }
        else if (IsWordEqualInsensitive(currentWord, "FOLLOW")) {
            if (!loggedIn) {
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
            }
            else {
                handle_follow();
            }
        }
        else if (IsWordEqualInsensitive(currentWord, "UNFOLLOW")) {
            if (!loggedIn) {
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
            }
            else {
                handle_unfollow();
            }
        }
        else if (IsWordEqualInsensitive(currentWord, "FOLLOWERS")) {
            if (!loggedIn) {
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
            }
            else {
                handle_follower();
            }
        }
        else if (IsWordEqualInsensitive(currentWord, "FOLLOWING")) {
            if (!loggedIn) {
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
            }
            else {
                handle_following();
            }
        }
        else if (IsWordEqualInsensitive(currentWord, "SAVE")) {
            SAVE();
        }
        else if (IsWordEqualInsensitive(currentWord, "LOAD")) {
            LOAD();
        }
        else if (IsWordEqualInsensitive(currentWord, "SHOW_FEED")) {
            if (!loggedIn) {
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
            }
            else {
                printf("do SHOW_FEED\n");
            }
        }
        else if (IsWordEqualInsensitive(currentWord, "TRENDING")) {
            if (!loggedIn) {
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
            }
            else {
                printf("do TRENDING\n");
            }
        }
        else if (IsWordEqualInsensitive(currentWord, "SEARCH_USER")) {
            if (!loggedIn) {
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
            }
            else {
                handle_search_user();
            }
        }
        else if (IsWordEqualInsensitive(currentWord, "SEARCH_POST")) {
            if (!loggedIn) {
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
            }
            else {
                handle_search_user();
            }
        }
        else if (IsWordEqualInsensitive(currentWord, "SEARCH_SUBGRODDIT")) {
            if (!loggedIn) {
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
            }
            else {
                handle_search_subgroddit();
            }
        }
        else if (IsWordEqualInsensitive(currentWord, "FRIEND_RECOMMENDATION")) {
            if (!loggedIn) {
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
            }
            else {
                handle_friend_recommendation();
            }
        }
        else if (IsWordEqualInsensitive(currentWord, "HELP")) {
            if (!loggedIn) {
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
            }
            else {
                printf("do HELP\n");
            }
        }
        else if (IsWordEqualInsensitive(currentWord, "ENABLE_HASHING")) {
            handle_enable_hashing();
        }
        else if (IsWordEqualInsensitive(currentWord, "ENABLE_ENCRYPTION")) {
            handle_enable_encryption();
        }
        else if (IsWordEqualInsensitive(currentWord, "DISABLE_ENCRYPTION")) {
            handle_disable_encryption();
        }
        else {
            printf("command invalid\n");
        }
    }

    return 0;
}