#include "adt/adt-sederhana.h"

/*Comment Constructor*/
Comment createComment(int comment_id, const char* post_id, const char* author_id,
                        int parent_comment_id, const char* content, int upvotes,
                        int downvotes) {
    Comment temp;
    temp.comment_id = comment_id;
    copy(&temp.post_id, post_id);
    copy(&temp.author_id, author_id);
    temp.parent_comment_id = parent_comment_id;
    copy(&temp.content, content);
    temp.upvotes = upvotes;
    temp.downvotes = downvotes;
    return temp;
}

/*Comment Selector*/
/*Comment Setter*/

/*Social Constructor*/
Social createSocial(const char* follower_id, const char* following_id) {
    Social temp;
    copy(&temp.follower_id, follower_id);
    copy(&temp.following_id, following_id);
    return temp;
}

/*Social Selector*/
/*Social Setter*/

/*Subgroddit Constructor*/
Subgroddit createSubgroddit(const char* subgroddit_id, const char* name) {
    Subgroddit temp;
    copy(&temp.subgroddit_id, subgroddit_id);
    copy(&temp.name, name);
    return temp;
}

/*Subgroddit Selector*/
/*Subgroddit Setter*/

/*User Constructor*/
User createUser(const char* user_id, const char* username, const char* password, int karma,
                const char* created_at) {
    User temp;
    copy(&temp.user_id, user_id);
    copy(&temp.username, username);
    copy(&temp.password, password);
    temp.karma = karma;
    if (created_at != NULL) {
        copy(&temp.created_at, created_at);
    } else {

    }
    return temp;
}

/*Post Constructor*/
Post createPost(const char* post_id, const char* subgroddit_id, const char* author_id,
                const char* title, const char* content, const char* created_at,
                int upvotes, int downvotes) {
    Post temp;
    copy(&temp.post_id, post_id);
    copy(&temp.subgroddit_id, subgroddit_id);
    copy(&temp.author_id, author_id);
    copy(&temp.title, title);
    copy(&temp.content, content);
    copy(&temp.created_at, created_at);

    temp.upvotes = upvotes;
    temp.downvotes = downvotes;
    return temp;
}

/*Voting Constructor*/
Voting createVoting(const char* user_id, TargetType target_type,
                    const char* target_id, VoteType vote_type) {
    Voting temp;
    copy(&temp.user_id, user_id);
    temp.target_type = target_type;
    copy(&temp.target_id, target_id);
    temp.vote_type = vote_type;
    return temp;
}
