#include "main.h"
#include "adt/include-all.h"

List listComment = NULL;
List listSocial = NULL;
List listSubgroddit = NULL;
List listVoting = NULL;
List listPost = NULL;
List listUser = NULL;

boolean loggedIn = false;
int userCount = 0;
User* curUser = NULL;

typedef enum CommandType {
    PERINTAH_INVALID = 0,

    PERINTAH_REGISTER,
    PERINTAH_LOGIN,
    PERINTAH_LOGOUT,
    PERINTAH_QUIT,

    PERINTAH_PROFILE,

    PERINTAH_POST,
    PERINTAH_VIEW_POST,
    PERINTAH_DELETE_POST,

    PERINTAH_CREATE_SUBGRODDIT,
    PERINTAH_VIEW_SUBGRODDIT,

    PERINTAH_COMMENT,
    PERINTAH_DELETE_COMMENT,

    PERINTAH_UPVOTE_POST,
    PERINTAH_DOWNVOTE_POST,
    PERINTAH_UNDO_VOTE_POST,

    PERINTAH_UPVOTE_COMMENT,
    PERINTAH_DOWNVOTE_COMMENT,
    PERINTAH_UNDO_VOTE_COMMENT,

    PERINTAH_FOLLOW,
    PERINTAH_UNFOLLOW,
    PERINTAH_FOLLOWERS,
    PERINTAH_FOLLOWING,

    PERINTAH_SAVE,
    PERINTAH_LOAD,

    PERINTAH_SHOW_FEED,

    PERINTAH_TRENDING,

    PERINTAH_SEARCH_USER,
    PERINTAH_SEARCH_POST,
    PERINTAH_SEARCH_SUBGRODDIT,

    PERINTAH_FRIEND_RECOMMENDATION

} CommandType;

typedef struct CommandInput {
    CommandType type;
    char data[NMax];
    int pos;
} CommandInput;

int countList(List l) {
    int count = 0;
    Node* p = l;

    while (p != NULL) {
        count++;
        p = p->next;
    }

    return count;
}

const char* targetTypeToString(TargetType t) {
    if (t == POST) {
        return "POST";
    }
    else {
        return "COMMENT";
    }
}

const char* voteTypeToString(VoteType v) {
    if (v == UPVOTE) {
        return "UPVOTE";
    }
    else {
        return "DOWNVOTE";
    }
}

void printAllUsers() {
    printf("===== USERS =====\n");
    Node* p = listUser;
    int idx = 1;

    while (p != NULL) {
        User* u = USER(p);

        printf("User #%d\n", idx);
        printf("  user_id (int) : %d\n", u->user_id);
        printf("  uID          : %d\n", u->uID);
        printf("  username     : %s\n", u->username.buffer);
        printf("  password     : %s\n", u->password.buffer);
        printf("  karma        : %d\n", u->karma);
        if (u->created_at != NULL) {
            printf("  created_at   : %s\n", u->created_at);
        }
        else {
            printf("  created_at   : (null)\n");
        }

        printf("\n");
        idx++;
        p = p->next;
    }
}

void printAllPosts() {
    printf("===== POSTS =====\n");
    Node* p = listPost;
    int idx = 1;

    while (p != NULL) {
        Post* post = POST(p);

        printf("Post #%d\n", idx);
        printf("  post_id        : %d\n", post->post_id);
        printf("  subgroddit_id  : %d\n", post->subgroddit_id);
        printf("  author_id      : %d\n", post->author_id);
        printf("  title          : %s\n", post->title.buffer);
        printf("  content        : %s\n", post->content.buffer);
        printf("  created_at     : %s\n", post->created_at.buffer);
        printf("  upvotes        : %d\n", post->upvotes);
        printf("  downvotes      : %d\n", post->downvotes);

        printf("\n");
        idx++;
        p = p->next;
    }
}

void printAllComments() {
    printf("===== COMMENTS =====\n");
    Node* p = listComment;
    int idx = 1;

    while (p != NULL) {
        Comment* c = COMMENT(p);

        printf("Comment #%d\n", idx);
        printf("  comment_id         : %d\n", c->comment_id);
        printf("  post_id            : %d\n", c->post_id);
        printf("  author_id          : %d\n", c->author_id);
        printf("  parent_comment_id  : %d\n", c->parent_comment_id);
        printf("  content            : %s\n", c->content.buffer);
        printf("  upvotes            : %d\n", c->upvotes);
        printf("  downvotes          : %d\n", c->downvotes);

        printf("\n");
        idx++;
        p = p->next;
    }
}

void printAllSocial() {
    printf("===== SOCIAL (FOLLOW) =====\n");
    Node* p = listSocial;
    int idx = 1;

    while (p != NULL) {
        Social* s = SOCIAL(p);

        printf("Social #%d\n", idx);
        printf("  follower_id  : %d\n", s->follower_id);
        printf("  following_id : %d\n", s->following_id);

        printf("\n");
        idx++;
        p = p->next;
    }
}

void printAllSubgroddits() {
    printf("===== SUBGRODDITS =====\n");
    Node* p = listSubgroddit;
    int idx = 1;

    while (p != NULL) {
        Subgroddit* s = SUBGRODDI(p);

        printf("Subgroddit #%d\n", idx);
        printf("  subgroddit_id : %d\n", s->subgroddit_id);
        printf("  name          : %s\n", s->name.buffer);

        printf("\n");
        idx++;
        p = p->next;
    }
}

void printAllVoting() {
    printf("===== VOTING =====\n");
    Node* p = listVoting;
    int idx = 1;

    while (p != NULL) {
        Voting* v = VOTING(p);

        printf("Voting #%d\n", idx);
        printf("  user_id     : %d\n", v->user_id);
        printf("  target_type : %s\n", targetTypeToString(v->target_type));
        printf("  target_id   : %d\n", v->target_id);
        printf("  vote_type   : %s\n", voteTypeToString(v->vote_type));

        printf("\n");
        idx++;
        p = p->next;
    }
}

CommandInput takeCommmand() {
    CommandInput cmd;
    cmd.type = PERINTAH_INVALID;
    cmd.data[0] = '\0';
    cmd.pos = 0;

    STARTWORD(' ');

    if (IsWordEqual(currentWord, "REGISTER")) {
        cmd.type = PERINTAH_REGISTER;
    }
    else if (IsWordEqual(currentWord, "LOGIN")) {
        cmd.type = PERINTAH_LOGIN;
    }
    else if (IsWordEqual(currentWord, "LOGOUT")) {
        cmd.type = PERINTAH_LOGOUT;
    }
    else if (IsWordEqual(currentWord, "QUIT")) {
        cmd.type = PERINTAH_QUIT;
    }
    else if (IsWordEqual(currentWord, "PROFILE")) {
        cmd.type = PERINTAH_PROFILE;
    }
    else if (IsWordEqual(currentWord, "POST")) {
        cmd.type = PERINTAH_POST;
    }
    else if (IsWordEqual(currentWord, "VIEW_POST")) {
        cmd.type = PERINTAH_VIEW_POST;
    }
    else if (IsWordEqual(currentWord, "DELETE_POST")) {
        cmd.type = PERINTAH_DELETE_POST;
    }
    else if (IsWordEqual(currentWord, "CREATE_SUBGRODDIT")) {
        cmd.type = PERINTAH_CREATE_SUBGRODDIT;
    }
    else if (IsWordEqual(currentWord, "VIEW_SUBGRODDIT")) {
        cmd.type = PERINTAH_VIEW_SUBGRODDIT;
    }
    else if (IsWordEqual(currentWord, "COMMENT")) {
        cmd.type = PERINTAH_COMMENT;
    }
    else if (IsWordEqual(currentWord, "DELETE_COMMENT")) {
        cmd.type = PERINTAH_DELETE_COMMENT;
    }
    else if (IsWordEqual(currentWord, "UPVOTE_POST")) {
        cmd.type = PERINTAH_UPVOTE_POST;
    }
    else if (IsWordEqual(currentWord, "DOWNVOTE_POST")) {
        cmd.type = PERINTAH_DOWNVOTE_POST;
    }
    else if (IsWordEqual(currentWord, "UNDO_VOTE_POST")) {
        cmd.type = PERINTAH_UNDO_VOTE_POST;
    }
    else if (IsWordEqual(currentWord, "UPVOTE_COMMENT")) {
        cmd.type = PERINTAH_UPVOTE_COMMENT;
    }
    else if (IsWordEqual(currentWord, "DOWNVOTE_COMMENT")) {
        cmd.type = PERINTAH_DOWNVOTE_COMMENT;
    }
    else if (IsWordEqual(currentWord, "UNDO_VOTE_COMMENT")) {
        cmd.type = PERINTAH_UNDO_VOTE_COMMENT;
    }
    else if (IsWordEqual(currentWord, "FOLLOW")) {
        cmd.type = PERINTAH_FOLLOW;
    }
    else if (IsWordEqual(currentWord, "UNFOLLOW")) {
        cmd.type = PERINTAH_UNFOLLOW;
    }
    else if (IsWordEqual(currentWord, "FOLLOWERS")) {
        cmd.type = PERINTAH_FOLLOWERS;
    }
    else if (IsWordEqual(currentWord, "FOLLOWING")) {
        cmd.type = PERINTAH_FOLLOWING;
    }
    else if (IsWordEqual(currentWord, "SAVE")) {
        cmd.type = PERINTAH_SAVE;
    }
    else if (IsWordEqual(currentWord, "LOAD")) {
        cmd.type = PERINTAH_LOAD;
    }
    else if (IsWordEqual(currentWord, "SHOW_FEED")) {
        cmd.type = PERINTAH_SHOW_FEED;
    }
    else if (IsWordEqual(currentWord, "TRENDING")) {
        cmd.type = PERINTAH_TRENDING;
    }
    else if (IsWordEqual(currentWord, "SEARCH_USER")) {
        cmd.type = PERINTAH_SEARCH_USER;
    }
    else if (IsWordEqual(currentWord, "SEARCH_POST")) {
        cmd.type = PERINTAH_SEARCH_POST;
    }
    else if (IsWordEqual(currentWord, "SEARCH_SUBGRODDIT")) {
        cmd.type = PERINTAH_SEARCH_SUBGRODDIT;
    }
    else if (IsWordEqual(currentWord, "FRIEND_RECOMMENDATION")) {
        cmd.type = PERINTAH_FRIEND_RECOMMENDATION;
    }
    else {
        cmd.type = PERINTAH_INVALID;
    }

    int i = 0;
    int pertama = 1;

    ADVWORD(' ');

    while (!EndWord && i < 255) {
        if (!pertama && i < 255) {
            cmd.data[i++] = ' ';
        }
        else {
            pertama = 0;
        }

        for (int j = 0; j < currentWord.Length && i < NMax; j++) {
            cmd.data[i++] = currentWord.TabWord[j];
        }

        ADVWORD(' ');
    }

    cmd.data[i] = '\0';

    return cmd;
}

int parseInteger(CommandInput* cmd) {
    Word kata;
    kata.Length = 0;

    int i = cmd->pos;

    while (cmd->data[i] == ' ' || cmd->data[i] == '\t') {
        i++;
    }

    while (cmd->data[i] != '\0' &&
           cmd->data[i] != ' ' &&
           cmd->data[i] != '\t' &&
           cmd->data[i] != ';' &&
           kata.Length < NMax) {
        kata.TabWord[kata.Length++] = cmd->data[i];
        i++;
    }

    cmd->pos = i;

    boolean valid;

    int hasil = WordToInt(kata, &valid);

    if (valid) {
        return hasil;
    }
    else {
        printf("INPUT TIDAK VALID, MOHON MASUKKAN INTEGER");
        return -1;
    }
}

void parseString(CommandInput* cmd, char hasil[NMax]) {
    Word kata;
    kata.Length = 0;

    int i = cmd->pos;

    while (cmd->data[i] == ' ' || cmd->data[i] == '\t') {
        i++;
    }

    if (cmd->data[i] == '"') {
        i++;

        while (cmd->data[i] != '\0' && cmd->data[i] != '"' && cmd->data[i] != ';' && kata.Length < NMax) {
            kata.TabWord[kata.Length++] = cmd->data[i];
            i++;
        }

        if (cmd->data[i] == '"') {
            i++;
        }
    }
    else {
        while (cmd->data[i] != '\0' && cmd->data[i] != ' ' && cmd->data[i] != '\t' && cmd->data[i] != ';' && kata.Length < NMax) {
            kata.TabWord[kata.Length++] = cmd->data[i];
            i++;
        }
    }

    cmd->pos = i;

    WordToString(kata, hasil);
}

int main() {
    printf("SELAMAT DATANG DI GRODDIT\n");
    printf("TEKAN HELP JIKA BUTUH BANTUAN\n");

    boolean running = true;

    while (running) {
        printf(">>> ");

        CommandInput input = takeCommmand();

        if (input.type == PERINTAH_REGISTER) {
            printf("do REGISTER\n");
        }
        else if (input.type == PERINTAH_LOGIN) {
            printf("do LOGIN\n");
        }
        else if (input.type == PERINTAH_LOGOUT) {
            printf("do LOGOUT\n");
        }
        else if (input.type == PERINTAH_QUIT) {
            printf("do QUIT\n");
            running = false;
        }
        else if (input.type == PERINTAH_PROFILE) {
            printf("do PROFILE\n");
        }
        else if (input.type == PERINTAH_POST) {
            printf("do POST\n");
        }
        else if (input.type == PERINTAH_VIEW_POST) {
            printf("do VIEW_POST\n");
        }
        else if (input.type == PERINTAH_DELETE_POST) {
            printf("do DELETE_POST\n");
        }
        else if (input.type == PERINTAH_CREATE_SUBGRODDIT) {
            printf("do CREATE_SUBGRODDIT\n");
        }
        else if (input.type == PERINTAH_VIEW_SUBGRODDIT) {
            printf("do VIEW_SUBGRODDIT\n");
        }
        else if (input.type == PERINTAH_COMMENT) {
            printf("do COMMENT\n");
        }
        else if (input.type == PERINTAH_DELETE_COMMENT) {
            printf("do DELETE_COMMENT\n");
        }
        else if (input.type == PERINTAH_UPVOTE_POST) {
            printf("do UPVOTE_POST\n");
        }
        else if (input.type == PERINTAH_DOWNVOTE_POST) {
            printf("do DOWNVOTE_POST\n");
        }
        else if (input.type == PERINTAH_UNDO_VOTE_POST) {
            printf("do UNDO_VOTE_POST\n");
        }
        else if (input.type == PERINTAH_UPVOTE_COMMENT) {
            printf("do UPVOTE_COMMENT\n");
        }
        else if (input.type == PERINTAH_DOWNVOTE_COMMENT) {
            printf("do DOWNVOTE_COMMENT\n");
        }
        else if (input.type == PERINTAH_UNDO_VOTE_COMMENT) {
            printf("do UNDO_VOTE_COMMENT\n");
        }
        else if (input.type == PERINTAH_FOLLOW) {
            printf("do FOLLOW\n");
        }
        else if (input.type == PERINTAH_UNFOLLOW) {
            printf("do UNFOLLOW\n");
        }
        else if (input.type == PERINTAH_FOLLOWERS) {
            printf("do FOLLOWERS\n");
        }
        else if (input.type == PERINTAH_FOLLOWING) {
            printf("do FOLLOWING\n");
        }
        else if (input.type == PERINTAH_SAVE) {
            SAVE();
        }
        else if (input.type == PERINTAH_LOAD) {
            printf("Melakukan LOAD dari config/data_config...\n");

            boolean ok = LOAD();

            if (ok) {
                printf("LOAD berhasil.\n\n");

                printAllUsers();
                printAllPosts();
                printAllComments();
                printAllVoting();
                printAllSocial();
                printAllSubgroddits();
            }
            else {
                printf("LOAD gagal.\n");
            }
        }
        else if (input.type == PERINTAH_SHOW_FEED) {
            printf("do SHOW_FEED\n");
        }
        else if (input.type == PERINTAH_TRENDING) {
            printf("do TRENDING\n");
        }
        else if (input.type == PERINTAH_SEARCH_USER) {
            printf("do SEARCH_USER\n");
        }
        else if (input.type == PERINTAH_SEARCH_POST) {
            printf("do SEARCH_POST\n");
        }
        else if (input.type == PERINTAH_SEARCH_SUBGRODDIT) {
            printf("do SEARCH_SUBGRODDIT\n");
        }
        else if (input.type == PERINTAH_FRIEND_RECOMMENDATION) {
            printf("do FRIEND_RECOMMENDATION\n");
        }
        else {
            printf("command invalid\n");
        }
    }

    return 0;
}
