#include <stdlib.h>
#include <string.h>
#include "../adt/include-all.h"

static void kataParseToCString(KataParse kata, char *hasil, int maxLength) {
    int n;

    if (kata.length < maxLength - 1) {
        n = kata.length;
    } else {
        n = maxLength - 1;
    }

    for (int i = 0; i < n; i++) {
        hasil[i] = kata.buffer[i];
    }
    hasil[n] = '\0';
}

static void dataStringFromKataParse(Data_string *string, KataParse kata) {
    char temp[N_MAX];
    kataParseToCString(kata, temp, N_MAX);
    copy(string, temp);
}

static char* cStringHeapFromKataParse(KataParse kata) {
    char temp[N_MAX];
    kataParseToCString(kata, temp, N_MAX);
    size_t len = strlen(temp);
    char *res = (char*) malloc(len + 1);
    if (res != NULL) {
        strcpy(res, temp);
    }
    return res;
}

static TargetType parseTargetType(KataParse kata) {
    char temp[N_MAX];
    kataParseToCString(kata, temp, N_MAX);
    if (string_strcmp(temp, "POST") == 0) {
        return POST;
    }
    return COMMENT;
}

static VoteType parseVoteType(KataParse kata) {
    char temp[N_MAX];
    kataParseToCString(kata, temp, N_MAX);
    if (string_strcmp(temp, "UPVOTE") == 0) {
        return UPVOTE;
    }
    return DOWNVOTE;
}

static void skipHeader(int jumlahKolom) {
    for (int i = 0; i < jumlahKolom && !endKataParse; i++) {
        ADVKATAPARSE();
    }
}

boolean loadComment(char* filename) {
    STARTKATAPARSE(filename);
    if (endKataParse) {
        return false;
    }

    skipHeader(7);
    if (endKataParse) {
        return true;
    }

    while (!endKataParse) {
        Comment temp;

        temp.comment_id = kataToIntParse(currentKataParse);
        ADVKATAPARSE();

        temp.post_id = kataToIntParse(currentKataParse);
        ADVKATAPARSE();

        temp.author_id = kataToIntParse(currentKataParse);
        ADVKATAPARSE();

        temp.parent_comment_id = kataToIntParse(currentKataParse);
        ADVKATAPARSE();

        dataStringFromKataParse(&temp.content, currentKataParse);
        ADVKATAPARSE();

        temp.upvotes = kataToIntParse(currentKataParse);
        ADVKATAPARSE();

        temp.downvotes = kataToIntParse(currentKataParse);
        ADVKATAPARSE();

        Comment *hasil = (Comment*) malloc(sizeof(Comment));
        *hasil = temp;
        push_back(&listComment, hasil);
    }

    return true;
}

boolean loadSocial(char* filename) {
    STARTKATAPARSE(filename);
    if (endKataParse) {
        return false;
    }

    skipHeader(2);
    if (endKataParse) {
        return true;
    }

    while (!endKataParse) {
        Social temp;

        temp.follower_id = kataToIntParse(currentKataParse);
        ADVKATAPARSE();

        temp.following_id = kataToIntParse(currentKataParse);
        ADVKATAPARSE();

        Social *hasil = (Social*) malloc(sizeof(Social));
        *hasil = temp;
        push_back(&listSocial, hasil);
    }

    return true;
}

boolean loadSubgroddit(char* filename) {
    STARTKATAPARSE(filename);
    if (endKataParse) {
        return false;
    }

    skipHeader(2);
    if (endKataParse) {
        return true;
    }

    while (!endKataParse) {
        Subgroddit temp;

        temp.subgroddit_id = kataToIntParse(currentKataParse);
        ADVKATAPARSE();

        dataStringFromKataParse(&temp.name, currentKataParse);
        ADVKATAPARSE();

        Subgroddit *hasil = (Subgroddit*) malloc(sizeof(Subgroddit));
        *hasil = temp;
        push_back(&listSubgroddit, hasil);
    }

    return true;
}

boolean loadVoting(char* filename) {
    STARTKATAPARSE(filename);
    if (endKataParse) {
        return false;
    }

    skipHeader(4);
    if (endKataParse) {
        return true;
    }

    while (!endKataParse) {
        Voting temp;

        temp.user_id = kataToIntParse(currentKataParse);
        ADVKATAPARSE();

        temp.target_type = parseTargetType(currentKataParse);
        ADVKATAPARSE();

        temp.target_id = kataToIntParse(currentKataParse);
        ADVKATAPARSE();

        temp.vote_type = parseVoteType(currentKataParse);
        ADVKATAPARSE();

        Voting *hasil = (Voting*) malloc(sizeof(Voting));
        *hasil = temp;
        push_back(&listVoting, hasil);
    }

    return true;
}

boolean loadPost(char* filename) {
    STARTKATAPARSE(filename);
    if (endKataParse) {
        return false;
    }

    skipHeader(8);
    if (endKataParse) {
        return true;
    }

    while (!endKataParse) {
        Post temp;

        temp.post_id = kataToIntParse(currentKataParse);
        ADVKATAPARSE();

        temp.subgroddit_id = kataToIntParse(currentKataParse);
        ADVKATAPARSE();

        temp.author_id = kataToIntParse(currentKataParse);
        ADVKATAPARSE();

        dataStringFromKataParse(&temp.title, currentKataParse);
        ADVKATAPARSE();

        dataStringFromKataParse(&temp.content, currentKataParse);
        ADVKATAPARSE();

        dataStringFromKataParse(&temp.created_at, currentKataParse);
        ADVKATAPARSE();

        temp.upvotes = kataToIntParse(currentKataParse);
        ADVKATAPARSE();

        temp.downvotes = kataToIntParse(currentKataParse);
        ADVKATAPARSE();

        Post *hasil = (Post*) malloc(sizeof(Post));
        *hasil = temp;
        push_back(&listPost, hasil);
    }

    return true;
}

boolean loadUser(char* filename) {
    STARTKATAPARSE(filename);
    if (endKataParse) {
        return false;
    }

    skipHeader(5);
    if (endKataParse) {
        return true;
    }

    while (!endKataParse) {
        User temp;

        temp.user_id = kataToIntParse(currentKataParse);
        ADVKATAPARSE();

        dataStringFromKataParse(&temp.username, currentKataParse);
        ADVKATAPARSE();

        dataStringFromKataParse(&temp.password, currentKataParse);
        ADVKATAPARSE();

        temp.karma = kataToIntParse(currentKataParse);
        ADVKATAPARSE();

        temp.created_at = cStringHeapFromKataParse(currentKataParse);
        ADVKATAPARSE();

        for (int i = 0; i < MAXUSER; i++) {
            temp.follower[i] = NULL;
            temp.following[i] = NULL;
        }

        User *hasil = (User*) malloc(sizeof(User));
        *hasil = temp;
        push_back(&listUser, hasil);
    }

    return true;
}

boolean LOAD(char* foldername) {
    (void)foldername;

    boolean success =
        loadComment("config/data_config/comment.csv") &&
        loadSocial("config/data_config/social.csv") &&
        loadSubgroddit("config/data_config/subgroddit.csv") &&
        loadVoting("config/data_config/voting.csv") &&
        loadPost("config/data_config/post.csv") &&
        loadUser("config/data_config/user.csv");

    return success;
}
