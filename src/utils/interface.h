#ifndef INTERFACE_H
#define INTERFACE_H

#include <stdio.h>
#include <time.h>

typedef enum {
    reset,
    red,
    green,
    yellow,
    blue,
    magenta,
    cyan,
    white
} Color;

void interface_logo_welcome();


void color(Color c);

void bold();
void bold_off();

void italic();
void italic_off();

void underline();
void underline_off();

void interface_welcome();

void interface_goodbye();

void interface_login();

void interface_register();

void interface_profile();

void interface_post();

void interface_view_post();

void interface_delete_post();

void interface_create_subgroddit();

void interface_view_subgroddit();

void interface_comment();

void interface_delete_comment();

void interface_upvote_post();

void interface_downvote_post();

void interface_undo_vote_post();

void interface_upvote_comment();

void interface_downvote_comment();

void interface_undo_vote_comment();

void interface_follow();

void interface_unfollow();

void interface_followers();

void interface_following();

void interface_save();

void interface_load();

void interface_dhow_feed();

void interface_trending();

void interface_search_user();

void interface_search_post();

void interface_search_subgroddit();

void interface_friend_recommendation();

#endif
