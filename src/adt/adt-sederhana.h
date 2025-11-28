#ifndef ADTSEDERHANA_H
#define ADTSEDERHANA_H

#include <stdlib.h>
#include "adt-string.h"
#include "boolean.h"

#define MAXUSER 1000


typedef struct Comment{
    // 1-index
    int comment_id;
    // post_id : P001
    Data_string post_id;
    // author_id : USER001
    Data_string author_id;
    // parent_comment_id : -1 = root, x = parent's comment_id
    int parent_comment_id;
    Data_string content;
    int upvotes;
    int downvotes;
} Comment;

typedef struct Social{
    // follower_id : USER001
    Data_string follower_id;
    // following_id : USER002
    Data_string following_id;
} Social;

typedef struct Subgroddit{
    // subgroddit_id : S001
    Data_string subgroddit_id;
    // start with r/
    Data_string name;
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
    Data_string user_id;
    // target_type : POST atau COMMENT
    TargetType target_type;
    // target_id : P001
    Data_string target_id ;
    // vote_type : UPVOTE atau DOWNVOTE
    VoteType vote_type;
} Voting;

typedef struct Post{
    // post_id : P001
    Data_string post_id;
    // subgroddit_id : S001
    Data_string subgroddit_id;
    // author_id : USER001
    Data_string author_id;
    Data_string title;
    Data_string content;
    Data_string created_at; // format :  "YYYY-MM-DD HH:MM:SS"
    int upvotes;
    int downvotes;
} Post;

typedef struct User{
    // user_id : P001;
    Data_string user_id;
    Data_string username;
    Data_string password;
    int karma;
    Data_string created_at; // format :  "YYYY-MM-DD HH:MM:SS"
    int uID; // Versi integer dari userID
    struct User* follower[MAXUSER];
    struct User* following[MAXUSER];
} User;

extern User* curUser;
extern int userCount;


// ==================================== CONSTRUCTOR ====================================

/* Comment Constructor */
Comment createComment(int comment_id,
                      const char* post_id,
                      const char* author_id,
                      int parent_comment_id,
                      const char* content,
                      int upvotes,
                      int downvotes);

/* Social Constructor */
Social createSocial(const char* follower_id,
                    const char* following_id);

/* Subgroddit Constructor */
Subgroddit createSubgroddit(const char* subgroddit_id,
                            const char* name);

/* User Constructor */
User createUser(const char* user_id,
                const char* username,
                const char* password,
                int karma,
                const char* created_at);

/* Post Constructor */
Post createPost(const char* post_id,
                const char* subgroddit_id,
                const char* author_id,
                const char* title,
                const char* content,
                const char* created_at,
                int upvotes,
                int downvotes);

/* Voting Constructor */
Voting createVoting(const char* user_id,
                    TargetType target_type,
                    const char* target_id,
                    VoteType vote_type);



#endif