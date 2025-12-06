#include <stdlib.h>
#include <time.h>
#include "adt/adt-sederhana.h"
#include "adt/adt-string.h"

Comment createComment(int comment_id, int post_id, int author_id, 
                      int parent_comment_id, char* content, int upvotes, 
                      int downvotes) {
    Comment temp;

    temp.comment_id = comment_id;
    temp.post_id = post_id;
    temp.author_id = author_id;
    temp.parent_comment_id = parent_comment_id;

    if (content != NULL) {
        copy(&temp.content, content);
    }

    temp.upvotes = upvotes;
    temp.downvotes = downvotes;

    return temp;
}

Social createSocial(int follower_id, int following_id) {
    Social temp;

    temp.follower_id = follower_id;
    temp.following_id = following_id;

    return temp;
}

Subgroddit createSubgroddit(int subgroddit_id, char* name) {
    Subgroddit temp;

    temp.subgroddit_id = subgroddit_id;

    if (name != NULL) {
        copy(&temp.name, name);
    }

    return temp;
}

User createUser(int user_id, char* username, char* password, int karma,
                char* created_at) {
    User temp;

    temp.user_id = user_id;
    temp.uID = user_id;

    if (username != NULL) {
        copy(&temp.username, username);
    }
    if (password != NULL) {
        copy(&temp.password, password);
    }

    temp.karma = karma;

    for (int i = 0; i < MAXUSER; i++) {
        temp.follower[i] = NULL;
        temp.following[i] = NULL;
    }

    if (created_at != NULL) {
        temp.created_at = created_at;
    } else {
        temp.created_at = NULL;
    }

    return temp;
}

Post createPost(int post_id, int subgroddit_id, int author_id,
                char* title, char* content, char* created_at,
                int upvotes, int downvotes) {
    Post temp;

    temp.post_id = post_id;
    temp.subgroddit_id = subgroddit_id;
    temp.author_id = author_id;

    if (title != NULL) {
        copy(&temp.title, title);
    }
    if (content != NULL) {
        copy(&temp.content, content);
    }
    if (created_at != NULL) {
        copy(&temp.created_at, created_at);
    }

    temp.upvotes = upvotes;
    temp.downvotes = downvotes;

    return temp;
}

Voting createVoting(int user_id, TargetType target_type, 
                    int target_id, VoteType vote_type) {
    Voting temp;

    temp.user_id = user_id;
    temp.target_type = target_type;
    temp.target_id = target_id;
    temp.vote_type = vote_type;

    return temp;
}

char* formatDate(Data_string rawTime) {
    (void) rawTime;
    return "";
}

int getIDVal(Word word) {
    int ret = 0;
    int len = word.Length;

    if (len >= 1 && word.TabWord[len - 1] >= '0' && word.TabWord[len - 1] <= '9') {
        ret += (word.TabWord[len - 1] - '0');
    }
    if (len >= 2 && word.TabWord[len - 2] >= '0' && word.TabWord[len - 2] <= '9') {
        ret += 10 * (word.TabWord[len - 2] - '0');
    }
    if (len >= 3 && word.TabWord[len - 3] >= '0' && word.TabWord[len - 3] <= '9') {
        ret += 100 * (word.TabWord[len - 3] - '0');
    }

    return ret;
}

time_t parse_date_manual(char* date_str) {
    struct tm tm = {0};
    int year, month, day, hour, minute, second;
    sscanf(date_str, "%d-%d-%d %d:%d:%d", &year, &month, &day, &hour, &minute, &second);
    
    tm.tm_year = year - 1900;
    tm.tm_mon = month - 1;
    tm.tm_mday = day;
    tm.tm_hour = hour;
    tm.tm_min = minute;
    tm.tm_sec = second;
    tm.tm_isdst = -1;
    return mktime(&tm);
}
