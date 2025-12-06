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

void invalidFunction(char* errorMsg) {
    printf("%s", errorMsg);
    while (!EndWord) {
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

        if (IsWordEqual(currentWord, "REGISTER")) {
            interface_register();
            handle_register();
        }
        else if (IsWordEqual(currentWord, "LOGIN")) {
            interface_login();
            handle_login();
        }
        else if (IsWordEqual(currentWord, "LOGOUT")) {
            handle_logout();
        }
        else if (IsWordEqual(currentWord, "QUIT")) {
            interface_goodbye();
            handle_quit();
            running = false;
        }
        else if (IsWordEqual(currentWord, "PROFILE")) {
            if (!loggedIn) {
                color(red);
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
                color(reset);
            }
            else {
                interface_profile();
                handle_profile();
            }
        }
        else if (IsWordEqual(currentWord, "POST")) {
            if (!loggedIn) {
                color(red);
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
                color(reset);
            }
            else {
                interface_post();
                handle_post();
            }
        }
        else if (IsWordEqual(currentWord, "VIEW_POST")) {
            if (!loggedIn) {
                color(red);
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
                color(reset);
            }
            else {
                interface_view_post();
                handle_view_post();
            }
        }
        else if (IsWordEqual(currentWord, "DELETE_POST")) {
            if (!loggedIn) {
                color(red);
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
                color(reset);
            }
            else {
                interface_delete_post();
                handle_delete_post();
            }
        }
        else if (IsWordEqual(currentWord, "CREATE_SUBGRODDIT")) {
            if (!loggedIn) {
                color(red);
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
                color(reset);
            }
            else {
                interface_create_subgroddit();
                handle_create_subgroddit();
            }
        }
        else if (IsWordEqual(currentWord, "VIEW_SUBGRODDIT")) {
            if (!loggedIn) {
                color(red);
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
                color(reset);
            }
            else {
                interface_view_subgroddit();
                handle_view_subgroddit();
            }
        }
        else if (IsWordEqual(currentWord, "COMMENT")) {
            if (!loggedIn) {
                color(red);
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
                color(reset);
            }
            else {
                interface_comment();
                handle_comment();
            }
        }
        else if (IsWordEqual(currentWord, "DELETE_COMMENT")) {
            if (!loggedIn) {
                color(red);
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
                color(reset);
            }
            else {
                interface_delete_comment();
                handle_delete_comment();
            }
        }
        else if (IsWordEqual(currentWord, "UPVOTE_POST")) {
            if (!loggedIn) {
                color(red);
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
                color(reset);
            }
            else {
                interface_upvote_post();
                handle_upvote_post();
            }
        }
        else if (IsWordEqual(currentWord, "DOWNVOTE_POST")) {
            if (!loggedIn) {
                color(red);
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
                color(reset);
            }
            else {
                interface_downvote_post();
                handle_downvote_post();
            }
        }
        else if (IsWordEqual(currentWord, "UNDO_VOTE_POST")) {
            if (!loggedIn) {
                color(red);
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
                color(reset);
            }
            else {
                interface_undo_vote_post();
                handle_undo_vote_post();
            }
        }
        else if (IsWordEqual(currentWord, "UPVOTE_COMMENT")) {
            if (!loggedIn) {
                color(red);
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
                color(reset);
            }
            else {
                interface_upvote_comment();
                handle_upvote_comment();
            }
        }
        else if (IsWordEqual(currentWord, "DOWNVOTE_COMMENT")) {
            if (!loggedIn) {
                color(red);
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
                color(reset);
            }
            else {
                interface_downvote_comment();
                handle_downvote_comment();
            }
        }
        else if (IsWordEqual(currentWord, "UNDO_VOTE_COMMENT")) {
            if (!loggedIn) {
                color(red);
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
                color(reset);
            }
            else {
                interface_undo_vote_comment();
                handle_undo_vote_comment();
            }
        }
        else if (IsWordEqual(currentWord, "FOLLOW")) {
            if (!loggedIn) {
                color(red);
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
                color(reset);
            }
            else {
                interface_follow();
                handle_follow();
            }
        }
        else if (IsWordEqual(currentWord, "UNFOLLOW")) {
            if (!loggedIn) {
                color(red);
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
                color(reset);
            }
            else {
                interface_unfollow();
                handle_unfollow();
            }
        }
        else if (IsWordEqual(currentWord, "FOLLOWERS")) {
            if (!loggedIn) {
                color(red);
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
                color(reset);
            }
            else {
                interface_followers();
                handle_follower();
            }
        }
        else if (IsWordEqual(currentWord, "FOLLOWING")) {
            if (!loggedIn) {
                color(red);
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
                color(reset);
            }
            else {
                interface_following();
                handle_following();
            }
        }
        else if (IsWordEqual(currentWord, "SAVE")) {
            interface_save();
            SAVE();
        }
        else if (IsWordEqual(currentWord, "LOAD")) {
            interface_load();
            LOAD();
        }
        else if (IsWordEqual(currentWord, "SHOW_FEED")) {
            if (!loggedIn) {
                color(red);
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
                color(reset);
            }
            else {
                printf("do SHOW_FEED\n");
            }
        }
        else if (IsWordEqual(currentWord, "TRENDING")) {
            if (!loggedIn) {
                color(red);
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
                color(reset);
            }
            else {
                printf("do TRENDING\n");
            }
        }
        else if (IsWordEqual(currentWord, "SEARCH_USER")) {
            if (!loggedIn) {
                color(red);
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
                color(reset);
            }
            else {
                interface_search_user();
                handle_search_user();
            }
        }
        else if (IsWordEqual(currentWord, "SEARCH_POST")) {
            if (!loggedIn) {
                color(red);
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
                color(reset);
            }
            else {
                interface_search_post();
                handle_search_post();
            }
        }
        else if (IsWordEqual(currentWord, "SEARCH_SUBGRODDIT")) {
            if (!loggedIn) {
                color(red);
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
                color(reset);
            }
            else {
                interface_search_subgroddit();
                handle_search_subgroddit();
            }
        }
        else if (IsWordEqual(currentWord, "FRIEND_RECOMMENDATION")) {
            if (!loggedIn) {
                color(red);
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
                color(reset);
            }
            else {
                interface_friend_recommendation();
                handle_friend_recommendation();
            }
        }
        else if (IsWordEqual(currentWord, "HELP")) {
            if (!loggedIn) {
                color(red);
                invalidFunction("Mohon lakukan login terlebih dahulu\n");
                color(reset);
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
            color(red);
            printf("command invalid\n");
            color(reset);
        }
    }

    return 0;
}