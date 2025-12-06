#include "main.h"
#include "adt/include-all.h"
#include "utils/interface.h"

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

void clearPita() {
    while(!EndWord) {
        ADVWORD(' ');
    }
}



int main() {
    initSecurity();
    parseContentModerationConfig();
    interface_welcome();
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
            interface_register();
            handle_register();
            clearPita();
        }
        else if (IsWordEqualInsensitive(currentWord, "LOGIN")) {
            interface_login();
            handle_login();
            clearPita();
        }
        else if (IsWordEqualInsensitive(currentWord, "LOGOUT")) {
            handle_logout();
            clearPita();
        }
        else if (IsWordEqualInsensitive(currentWord, "QUIT")) {
            interface_goodbye();
            handle_quit();
            clearPita();
            running = false;
        }
        else if (IsWordEqualInsensitive(currentWord, "PROFILE")) {
            if (!loggedIn) {
                color(red);
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
                color(reset);
            }
            else {
                interface_profile();
                handle_profile();
                clearPita();
            }
        }
        else if (IsWordEqualInsensitive(currentWord, "POST")) {
            if (!loggedIn) {
                color(red);
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
                color(reset);
            }
            else {
                interface_post();
                handle_post();
                clearPita();
            }
        }
        else if (IsWordEqualInsensitive(currentWord, "VIEW_POST")) {
            if (!loggedIn) {
                color(red);
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
                color(reset);
            }
            else {
                interface_view_post();
                handle_view_post();
                clearPita();
            }
        }
        else if (IsWordEqualInsensitive(currentWord, "DELETE_POST")) {
            if (!loggedIn) {
                color(red);
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
                color(reset);
            }
            else {
                interface_delete_post();
                handle_delete_post();
                clearPita();
            }
        }
        else if (IsWordEqualInsensitive(currentWord, "CREATE_SUBGRODDIT")) {
            if (!loggedIn) {
                color(red);
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
                color(reset);
            }
            else {
                interface_create_subgroddit();
                handle_create_subgroddit();
                clearPita();
            }
        }
        else if (IsWordEqualInsensitive(currentWord, "VIEW_SUBGRODDIT")) {
            if (!loggedIn) {
                color(red);
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
                color(reset);
            }
            else {
                interface_view_subgroddit();
                handle_view_subgroddit();
                clearPita();
            }
        }
        else if (IsWordEqualInsensitive(currentWord, "COMMENT")) {
            if (!loggedIn) {
                color(red);
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
                color(reset);
            }
            else {
                interface_comment();
                handle_comment();
                clearPita();
            }
        }
        else if (IsWordEqualInsensitive(currentWord, "DELETE_COMMENT")) {
            if (!loggedIn) {
                color(red);
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
                color(reset);
            }
            else {
                interface_delete_comment();
                handle_delete_comment();
                clearPita();
            }
        }
        else if (IsWordEqualInsensitive(currentWord, "UPVOTE_POST")) {
            if (!loggedIn) {
                color(red);
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
                color(reset);
            }
            else {
                interface_upvote_post();
                handle_upvote_post();
                clearPita();
            }
        }
        else if (IsWordEqualInsensitive(currentWord, "DOWNVOTE_POST")) {
            if (!loggedIn) {
                color(red);
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
                color(reset);
            }
            else {
                interface_downvote_post();
                handle_downvote_post();
                clearPita();
            }
        }
        else if (IsWordEqualInsensitive(currentWord, "UNDO_VOTE_POST")) {
            if (!loggedIn) {
                color(red);
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
                color(reset);
            }
            else {
                interface_undo_vote_post();
                handle_undo_vote_post();
                clearPita();
            }
        }
        else if (IsWordEqualInsensitive(currentWord, "UPVOTE_COMMENT")) {
            if (!loggedIn) {
                color(red);
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
                color(reset);
            }
            else {
                interface_upvote_comment();
                handle_upvote_comment();
                clearPita();
            }
        }
        else if (IsWordEqualInsensitive(currentWord, "DOWNVOTE_COMMENT")) {
            if (!loggedIn) {
                color(red);
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
                color(reset);
            }
            else {
                interface_downvote_comment();
                handle_downvote_comment();
                clearPita();
            }
        }
        else if (IsWordEqualInsensitive(currentWord, "UNDO_VOTE_COMMENT")) {
            if (!loggedIn) {
                color(red);
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
                color(reset);
            }
            else {
                interface_undo_vote_comment();
                handle_undo_vote_comment();
                clearPita();
            }
        }
        else if (IsWordEqualInsensitive(currentWord, "FOLLOW")) {
            if (!loggedIn) {
                color(red);
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
                color(reset);
            }
            else {
                interface_follow();
                handle_follow();
                clearPita();
            }
        }
        else if (IsWordEqualInsensitive(currentWord, "UNFOLLOW")) {
            if (!loggedIn) {
                color(red);
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
                color(reset);
            }
            else {
                interface_unfollow();
                handle_unfollow();
                clearPita();
            }
        }
        else if (IsWordEqualInsensitive(currentWord, "FOLLOWERS")) {
            if (!loggedIn) {
                color(red);
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
                color(reset);
            }
            else {
                interface_followers();
                handle_follower();
                clearPita();
            }
        }
        else if (IsWordEqualInsensitive(currentWord, "FOLLOWING")) {
            if (!loggedIn) {
                color(red);
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
                color(reset);
            }
            else {
                interface_following();
                handle_following();
                clearPita();
            }
        }
        else if (IsWordEqualInsensitive(currentWord, "SAVE")) {
            interface_save();
            SAVE();
        }
        else if (IsWordEqualInsensitive(currentWord, "LOAD")) {
            interface_load();
            LOAD();
        }
        else if (IsWordEqualInsensitive(currentWord, "SHOW_FEED")) {
            if (!loggedIn) {
                color(red);
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
                color(reset);
            }
            else {
                handle_show_feed();
            }
        }
        else if (IsWordEqualInsensitive(currentWord, "TRENDING")) {
            if (!loggedIn) {
                color(red);
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
                color(reset);
            }
            else {
                handle_trending();
            }
        }
        else if (IsWordEqualInsensitive(currentWord, "SEARCH_USER")) {
            if (!loggedIn) {
                color(red);
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
                color(reset);
            }
            else {
                interface_search_user();
                handle_search_user();
                clearPita();
            }
        }
        else if (IsWordEqualInsensitive(currentWord, "SEARCH_POST")) {
            if (!loggedIn) {
                color(red);
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
                color(reset);
            }
            else {
                interface_search_post();
                handle_search_post();
                clearPita();
            }
        }
        else if (IsWordEqualInsensitive(currentWord, "SEARCH_SUBGRODDIT")) {
            if (!loggedIn) {
                color(red);
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
                color(reset);
            }
            else {
                interface_search_subgroddit();
                handle_search_subgroddit();
                clearPita();
            }
        }
        else if (IsWordEqualInsensitive(currentWord, "FRIEND_RECOMMENDATION")) {
            if (!loggedIn) {
                color(red);
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
                color(reset);
            }
            else {
                interface_friend_recommendation();
                handle_friend_recommendation();
                clearPita();
            }
        }
        else if (IsWordEqualInsensitive(currentWord, "HELP")) {
            if (!loggedIn) {
                color(red);
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
                color(reset);
            }
            else {
                printf("do HELP\n");
            }
        }
        else if (IsWordEqualInsensitive(currentWord, "ENABLE_HASHING")) {
            handle_enable_hashing();
            clearPita();
        }
        else if (IsWordEqualInsensitive(currentWord, "ENABLE_ENCRYPTION")) {
            handle_enable_encryption();
            clearPita();
        }
        else if (IsWordEqualInsensitive(currentWord, "DISABLE_ENCRYPTION")) {
            handle_disable_encryption();
            clearPita();
        }
        else {
            color(red);
            printf("command invalid\n");
            color(reset);
            clearPita();
        }
    }

    return 0;
}
