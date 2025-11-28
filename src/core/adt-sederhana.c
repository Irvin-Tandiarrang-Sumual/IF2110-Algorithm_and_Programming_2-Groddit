#include "adt/include-all.h"

/*Comment Constructor*/
Comment createComment(int comment_id, const String* post_id, const String* author_id, 
                        int parent_comment_id, const String* content, int upvotes, 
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
Social createSocial(const String* follower_id, const String* following_id) {
    Social temp;
    copy(&temp.follower_id, follower_id);
    copy(&temp.following_id, following_id);
    return temp;
}

/*Social Selector*/
/*Social Setter*/

/*Subgroddit Constructor*/
Subgroddit createSubgroddit(const String* subgroddit_id, const String* name) {
    Subgroddit temp;
    copy(&temp.subgroddit_id, subgroddit_id);
    copy(&temp.name, name);
    return temp;
}

/*Subgroddit Selector*/
/*Subgroddit Setter*/

/*User Constructor*/
User createUser(const String* user_id, const String* username, const String* password, int karma,
                const String* created_at) {
    User temp;
    copy(&temp.user_id, user_id);
    copy(&temp.username, username);
    copy(&password, password);
    temp.karma = karma;
    copy(&created_at, created_at);
    return temp;
}

/*Post Constructor*/
Post createPost(const String* post_id, const String* subgroddit_id, const String* author_id,
                const String* title, const String* content, const String* created_at,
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
Voting createVoting(const String* user_id, TargetType target_type,
                    const String* target_id, VoteType vote_type) {
    Voting temp;
    copy(&temp.user_id, user_id);
    temp.target_type = target_type;
    copy(&temp.target_id, target_id);
    temp.vote_type = vote_type;
    return temp;
}
