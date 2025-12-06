#ifndef ADTSEDERHANA_H
#define ADTSEDERHANA_H

#include <stdlib.h>
#include "adt-string.h"
#include "time.h"
#include "boolean.h"
#include "mesinkata.h"

#define MAXUSER 1000
#define MAX_DESC_COUNT 1000

extern boolean loggedIn;

typedef struct Comment{
    // 1-index
    int comment_id;
    // post_id nda sudah sudah login.: P001
    int post_id;
    // author_id : USER001
    int author_id;
    // parent_comment_id : -1 = root, x = parent's comment_id
    int parent_comment_id;
    Data_string content;
    int upvotes;
    int downvotes;
} Comment;

typedef struct Social{
    // follower_id : USER001
    int follower_id;
    // following_id : USER002
    int following_id;
} Social;

typedef struct Subgroddit{
    // subgroddit_id : S001
    int subgroddit_id;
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
    int user_id;
    // target_type : POST atau COMMENT
    TargetType target_type;
    // target_id : P001
    int target_id ;
    // vote_type : UPVOTE atau DOWNVOTE
    VoteType vote_type;
} Voting;

typedef struct Post{
    // post_id : P001
    int post_id;
    // subgroddit_id : S001
    int subgroddit_id;
    // author_id : USER001
    int author_id;
    Data_string title;
    Data_string content;
    Data_string created_at; // format :  "YYYY-MM-DD HH:MM:SS"
    int upvotes;
    int downvotes;
} Post;

typedef struct User{
    // user_id : P001;
    int user_id;
    Data_string username;
    Data_string password;
    int karma;
    int uID; // Versi integer dari userID
    struct User* follower[MAXUSER];
    struct User* following[MAXUSER];
    // TODO : date
    char* created_at;
} User;

extern User* curUser;
extern int userCount;


// ==================================== CONSTRUCTOR ====================================

/*Comment Constructor*/
Comment createComment(int comment_id, int post_id, int author_id, 
                        int parent_comment_id, char* content, int upvotes, 
                        int downvotes);
/*Social Constructor*/
Social createSocial(int follower_id, int following_id);

/*Subgroddit Constructor*/
Subgroddit* createSubgroddit(int subgroddit_id, const char* name);

void SubgrodditDestroy(Subgroddit *s);

/*User Constructor*/
User createUser(int user_id, char* username, char* password, int karma, 
                char* created_at);

/*Post Constructor*/
Post createPost(int post_id, int subgroddit_id, int author_id,
                char* title, char* content, char* created_at,
                int upvotes, int downvotes);

/*Voting Constructor*/
Voting createVoting(int user_id, TargetType target_type, 
                    int target_id, VoteType vote_type);


// ==================================================================================

char* formatDate(Data_string rawTime);
//     struct tm *t = localtime(&rawTime);
    
//     int year = t->tm_year + 1900;
//     int month = t->tm_mon + 1;
//     int day = t->tm_mday;

//     char* str = (char*)malloc(11 * sizeof(char));
//     if (str == NULL) return NULL;

//     str[0] = (year / 1000) + '0'; 
//     str[1] = ((year / 100) % 10) + '0';
//     str[2] = ((year / 10) % 10) + '0';
//     str[3] = (year % 10) + '0';

//     str[4] = '/';

//     str[5] = (month / 10) + '0';
//     str[6] = (month % 10) + '0';

//     str[7] = '/';

//     str[8] = (day / 10) + '0';
//     str[9] = (day % 10) + '0';

//     str[10] = '\0';

//     return str;
// }

// void generateID(char prefix, char* newID[],int idValue){
//     newID[0] = prefix;

//     newID[1] = (idValue / 100) + '0'; 
//     newID[2] = ((idValue / 10) % 10) + '0';
//     newID[3] = (idValue % 10) + '0';
//     newID[4] = '\0';
// }

int getIDVal(Word word);
//     int ret = 0;
//     int len = word.Length;
//     ret += word.TabWord[len-1] - '0';
//     ret += 10 * (word.TabWord[len-2] - '0');
//     ret += 100 * (word.TabWord[len-3] - '0');
//     return;
// }

time_t parse_date(char* date_str);

#endif