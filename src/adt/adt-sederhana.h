#ifndef ADTSEDERHANA_H
#define ADTSEDERHANA_H

#include <stdlib.h>
#include "include-all.h"

typedef struct Comment{
    // 1-index
    int comment_id;
    // post_id : P001
    String post_id;
    // author_id : USER001
    String author_id;
    // parent_comment_id : -1 = root, x = parent's comment_id
    int parent_comment_id;
    String content;
    int upvotes;
    int downvotes;
} Comment;

typedef struct Social{
    // follower_id : USER001
    String follower_id;
    // following_id : USER002
    String following_id;
} Social;

typedef struct Subgroddit{
    // subgroddit_id : S001
    String subgroddit_id;
    // start with r/
    String name;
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
    String user_id;
    // target_type : POST atau COMMENT
    TargetType target_type;
    // target_id : P001
    String target_id ;
    // vote_type : UPVOTE atau DOWNVOTE
    VoteType vote_type;
} Voting;

typedef struct Post{
    // post_id : P001
    String post_id;
    // subgroddit_id : S001
    String subgroddit_id;
    // author_id : USER001
    String author_id;
    String title;
    String content;
    String created_at; // format :  "YYYY-MM-DD HH:MM:SS"
    int upvotes;
    int downvotes;
} Post;

typedef struct User{
    // user_id : P001;
    String user_id;
    String username;
    String password;
    int karma;
    String created_at; // format :  "YYYY-MM-DD HH:MM:SS"
} User;

#endif