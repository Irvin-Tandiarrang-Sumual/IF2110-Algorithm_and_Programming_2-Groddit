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