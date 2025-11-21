#ifndef ADTSEDERHANA_H
#define ADTSEDERHANA_H

#include <stdlib.h>
#include "boolean.h"

#define MAXUSER 1000


typedef struct Comment{
    // 1-index
    int comment_id;
    // post_id nda sudah sudah login.: P001
    char* post_id;
    // author_id : USER001
    char* author_id;
    // parent_comment_id : -1 = root, x = parent's comment_id
    int parent_comment_id;
    char* content;
    int upvotes;
    int downvotes;
} Comment;

typedef struct Social{
    // follower_id : USER001
    char* follower_id;
    // following_id : USER002
    char* following_id;
} Social;

typedef struct Subgroddit{
    // subgroddit_id : S001
    char* subgroddit_id;
    // start with r/
    char* name;
} Subgroddit;


// enumerator target type
typedef enum {
    POST,
    COMMENT
} TargetType;

// enumerator vote type
typedef enum {
    UPVOTE,
    DOWNVOTE
} VoteType;

typedef struct Voting{
    // user_id : USER001
    char* user_id;
    // target_type : POST atau COMMENT
    TargetType target_type;
    // target_id : P001
    char* target_id ;
    // vote_type : UPVOTE atau DOWNVOTE
    VoteType vote_type;
} Voting;

typedef struct Post{
    // post_id : P001
    char* post_id;
    // subgroddit_id : S001
    char* subgroddit_id;
    // author_id : USER001
    char* author_id;
    char* title;
    char* content;
    char* created_at; // format :  "YYYY-MM-DD HH:MM:SS"
    int upvotes;
    int downvotes;
} Post;

typedef struct User{
    // user_id : P001;
    char* user_id;
    char* username;
    char* password;
    int karma;
    int uID; // Versi integer dari userID
    struct User* follower[MAXUSER];
    struct User* following[MAXUSER];
    // TODO : date
    char* created_at;
} User;

extern User* curUser;
extern int userCount = 0;

#endif