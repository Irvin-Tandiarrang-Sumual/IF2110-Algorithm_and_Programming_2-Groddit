#include "adt/include-all.h"

/*Comment Constructor*/
Comment createComment(int comment_id, Word post_id, Word author_id, 
                        int parent_comment_id, Word content, int upvotes, 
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
Social createSocial(Word follower_id, Word following_id) {
    Social temp;
    temp.follower_id = follower_id;
    temp.following_id = following_id;
    return temp;
}

/*Social Selector*/
/*Social Setter*/

/*Subgroddit Constructor*/
Subgroddit createSubgroddit(Word subgroddit_id, Word name) {
    Subgroddit temp;
    temp.subgroddit_id = subgroddit_id;
    temp.name = name;
    return temp;
}

/*Subgroddit Selector*/
/*Subgroddit Setter*/

/*User Constructor*/
User createUser(Word user_id, Word username, Word password, int karma, 
                Word created_at) {
    User temp;
    temp.user_id = user_id;
    temp.username = username;
    temp.password = password;
    temp.karma = karma;
    temp.created_at = created_at;
    return temp;
}

/*Post Constructor*/
Post createPost(Word post_id, Word subgroddit_id, Word author_id,
                Word title, Word content, Word created_at,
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
Voting createVoting(Word user_id, TargetType target_type, 
                    Word target_id, VoteType vote_type) {
    Voting temp;
    temp.user_id = user_id;
    temp.target_type = target_type;
    temp.target_id = target_id;
    temp.vote_type = vote_type;
    return temp;
}
