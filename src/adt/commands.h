#ifndef COMMANDS_H
#define COMMANDS_H

#include "adt-string.h"

// ================= DEFINISI STRUKTUR =================
typedef void (*CommandHandler)(void); 

typedef struct Command {
    char *name;
    CommandHandler handler;
    char *help_text;
} Command;

// ================= FUNCTION PROTOTYPES =================

// F01 - Auth
void handle_register();
void handle_login();
void handle_logout();
void handle_quit();

// F04 - Profile
void handle_profile();

// F05 - Post
void handle_post();
void handle_view_post();
void handle_delete_post();

// F06 - Subgroddit
void handle_create_subgroddit();
void handle_view_subgroddit();

// F07 - Comment
void handle_comment();
void handle_delete_comment();

// F08 - Voting (NEW)
void handle_upvote_post();
void handle_downvote_post();
void handle_upvote_comment();
void handle_downvote_comment();
// Bonus - Security
void handle_enable_hashing();
void handle_enable_encryption();
void handle_disable_encryption();

// ================= Baru ditambahin=======================================
void handle_undo_vote_post();
void handle_undo_vote_comment();

// Social
void handle_follow();
void handle_unfollow();
void handle_follower();
void handle_following();
void handle_friend_recommendation();
void handle_search_user();
void handle_search_subgroddit();
void handle_search_post();

// Feed
int cmp_asc(const Data_string *a, const Data_string *b);
int cmp_des(const Data_string *a, const Data_string *b);
void handle_show_feed();

// Trending
void handle_trending();

// Extras
void handle_help();

// ================= 3. DAFTAR COMMAND =================

// Update jumlah command
// static int NUM_COMMANDS = 16; 

// Array Command
// Menggunakan 'static' atau definisikan di .c untuk menghindari error 'multiple definition'
// static Command commands[] = {
//     // F03: Auth
//     { "REGISTER",     handle_register,         "Registers a new user"},
//     { "LOGIN",        handle_login,            "Logs the user in" },
//     { "LOGOUT",       handle_logout,           "Logs the user out" },
//     { "EXIT",         handle_quit,             "Exits the program"},
    
//     // F04: Profile
//     { "PROFILE",      handle_profile,          "Displays the profile of a user"},
    
//     // F05: Post
//     // { "POST",         handle_post,             "Creates a new post"},
//     // { "VIEW_POST",    handle_view_post,        "Display selected post"},
//     // { "DELETE_POST",  handle_delete_post,      "Deletes the selected post"},
    
//     // // F06: Subgroddit
//     // { "CREATE_SUBGRODDIT", handle_create_subgroddit, "Creates a new subgroddit"},
//     // { "VIEW_SUBGRODDIT",   handle_view_subgroddit,   "Displays a subgroddit"},
    
//     // // F07: Comment
//     // { "COMMENT",        handle_comment,          "Create a new comment"},
//     // { "DELETE_COMMENT", handle_delete_comment,   "Delete a comment" },

//     // F08: Voting
//     { "UPVOTE_POST",      handle_upvote_post,      "Upvote a post"},
//     { "DOWNVOTE_POST",    handle_downvote_post,    "Downvote a post"},
//     { "UPVOTE_COMMENT",   handle_upvote_comment,   "Upvote a comment"},
//     { "DOWNVOTE_COMMENT", handle_downvote_comment, "Downvote a comment"}
// };

#endif