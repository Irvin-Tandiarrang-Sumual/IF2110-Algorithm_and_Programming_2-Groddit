#ifndef ADTSEDERHANA_H
#define ADTSEDERHANA_H

#include <stdlib.h>
#include "include-all.h"

typedef struct Comment{
    // 1-index
    int comment_id;
    // post_id : P001
    Word post_id;
    // author_id : USER001
    Word author_id;
    // parent_comment_id : -1 = root, x = parent's comment_id
    int parent_comment_id;
    Word content;
    int upvotes;
    int downvotes;
} Comment;

typedef struct Social{
    // follower_id : USER001
    Word follower_id;
    // following_id : USER002
    Word following_id;
} Social;

typedef struct Subgroddit{
    // subgroddit_id : S001
    Word subgroddit_id;
    // start with r/
    Word name;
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
    Word user_id;
    // target_type : POST atau COMMENT
    TargetType target_type;
    // target_id : P001
    Word target_id ;
    // vote_type : UPVOTE atau DOWNVOTE
    VoteType vote_type;
} Voting;

typedef struct Post{
    // post_id : P001
    Word post_id;
    // subgroddit_id : S001
    Word subgroddit_id;
    // author_id : USER001
    Word author_id;
    Word title;
    Word content;
    Word created_at; // format :  "YYYY-MM-DD HH:MM:SS"
    int upvotes;
    int downvotes;
} Post;

typedef struct User{
    // user_id : P001;
    Word user_id;
    Word username;
    Word password;
    int karma;
    Word created_at; // format :  "YYYY-MM-DD HH:MM:SS"
} User;

#endif