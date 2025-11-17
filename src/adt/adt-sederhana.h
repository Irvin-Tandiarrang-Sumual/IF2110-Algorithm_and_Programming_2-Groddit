#ifndef ADTSEDERHANA_H
#define ADTSEDERHANA_H

#include <stdlib.h>
#include "graph.h"
#include "boolean.h"

#define MAXUSER 1000

typedef struct Comment{
    // 1-index
    int comment_id;
    // post_id : P001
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

typedef struct Voting{

} Voting;

typedef struct Post{

} Post;

typedef struct User{
    char* userID;
    char* username;
    char* password;
    int karma;
    int uID; // Versi integer dari userID
    User* follower[MAXUSER];
    User* following[MAXUSER];
    // TODO : date
} User;

#endif