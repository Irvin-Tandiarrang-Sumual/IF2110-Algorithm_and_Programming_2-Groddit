#include "adt/adt-sederhana.h"

/*Comment Constructor*/
Comment createComment(int comment_id, char* post_id, char* author_id, 
                        int parent_comment_id, char* content, int upvotes, 
                        int downvotes) {
    Comment temp;
    temp.comment_id = comment_id;
    temp.post_id = post_id;
    temp.author_id = author_id;
    temp.parent_comment_id = parent_comment_id;
    temp.content = content;
    temp.upvotes = upvotes;
    temp.downvotes = downvotes;
    return temp;
}

/*Comment Selector*/
/*Comment Setter*/

/*Social Constructor*/
Social createSocial(char* follower_id, char* following_id) {
    Social temp;
    temp.follower_id = follower_id;
    temp.following_id = following_id;
    return temp;
}

/*Social Selector*/
/*Social Setter*/

/*Subgroddit Constructor*/
Subgroddit createSubgroddit(char* subgroddit_id, char* name) {
    Subgroddit temp;
    temp.subgroddit_id = subgroddit_id;
    temp.name = name;
    return temp;
}

/*Subgroddit Selector*/
/*Subgroddit Setter*/

/*User Constructor*/
User createUser(char* user_id, char* username, char* password, int karma, 
                char* created_at) {
    User temp;
    temp.user_id = user_id;
    temp.username = username;
    temp.password = password;
    temp.karma = karma;
    temp.created_at = created_at;
    return temp;
}

/*Post Constructor*/
Post createPost(char* post_id, char* subgroddit_id, char* author_id,
                char* title, char* content, char* created_at,
                int upvotes, int downvotes) {
    Post temp;
    temp.post_id = post_id;
    temp.subgroddit_id = subgroddit_id;
    temp.author_id = author_id;
    temp.title = title;
    temp.content = content;
    temp.created_at = created_at;
    temp.upvotes = upvotes;
    temp.downvotes = downvotes;
    return temp;
}

/*Voting Constructor*/
Voting createVoting(char* user_id, TargetType target_type, 
                    char* target_id, VoteType vote_type) {
    Voting temp;
    temp.user_id = user_id;
    temp.target_type = target_type;
    temp.target_id = target_id;
    temp.vote_type = vote_type;
    return temp;
}
