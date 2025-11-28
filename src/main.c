#include "main.h"
#include "adt/include-all.h"

List listComment = NULL;
List listSocial = NULL;
List listSubgroddit = NULL;
List listVoting = NULL;
List listPost = NULL;
List listUser = NULL;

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

CommandInput takeCommmand() {
    CommandInput cmd;
    cmd.type = PERINTAH_INVALID;
    cmd.data[0] = '\0';
    cmd.pos = 0;

    STARTWORD();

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

    ADVWORD();

    while (!EndWord && i < 255) {
        if (!pertama && i < 255) {
            cmd.data[i++] = ' ';
        } else {
            pertama = 0;
        }

        for (int j = 0; j < currentWord.Length && i < NMax; j++) {
            cmd.data[i++] = currentWord.TabWord[j];
        }

        ADVWORD();
    }

    cmd.data[i] = '\0';

    return cmd;
}

int parseInteger(CommandInput *cmd) {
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

void parseString(CommandInput *cmd, char hasil[NMax]) {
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
            int hasilint = parseInteger(&input);
            char hasilstring[NMax];
            parseString(&input, hasilstring);
            printf("%d\n", hasilint);
            printf("%s", hasilstring);
        }
        else if (input.type == PERINTAH_LOGIN) {
            printf("%d", input.type);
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
            printf("do SAVE\n");
            SAVE("");
        }
        else if (input.type == PERINTAH_LOAD) {
            printf("do LOAD\n");
            if (LOAD("")) {
                printf("LOAD SUCCESS\n");

                printf("\n=== USERS (len = %d) ===\n", length(listUser));
                Node *curUser = listUser;
                int i = 1;
                while (curUser != NULL) {
                    User *u = USER(curUser);
                    printf("#%d: id=%s, username=%s, password=%s, karma=%d, created_at=%s\n",
                        i,
                        u->user_id.buffer,
                        u->username.buffer,
                        u->password.buffer,
                        u->karma,
                        u->created_at.buffer);
                    curUser = curUser->next;
                    i++;
                }

                printf("\n=== SUBGRODDIT (len = %d) ===\n", length(listSubgroddit));
                Node *curSub = listSubgroddit;
                i = 1;
                while (curSub != NULL) {
                    Subgroddit *sg = SUBGRODDI(curSub);
                    printf("#%d: id=%s, name=%s\n",
                        i,
                        sg->subgroddit_id.buffer,
                        sg->name.buffer);
                    curSub = curSub->next;
                    i++;
                }

                printf("\n=== POSTS (len = %d) ===\n", length(listPost));
                Node *curPost = listPost;
                i = 1;
                while (curPost != NULL) {
                    Post *p = POST(curPost);
                    printf("#%d: id=%s, subgroddit=%s, author=%s, title=%s, content=%s, created_at=%s, up=%d, down=%d\n",
                        i,
                        p->post_id.buffer,
                        p->subgroddit_id.buffer,
                        p->author_id.buffer,
                        p->title.buffer,
                        p->content.buffer,
                        p->created_at.buffer,
                        p->upvotes,
                        p->downvotes);
                    curPost = curPost->next;
                    i++;
                }

                printf("\n=== COMMENTS (len = %d) ===\n", length(listComment));
                Node *curCom = listComment;
                i = 1;
                while (curCom != NULL) {
                    Comment *c = COMMENT(curCom);
                    printf("#%d: id=%d, post_id=%s, author_id=%s, parent=%d, content=%s, up=%d, down=%d\n",
                        i,
                        c->comment_id,
                        c->post_id.buffer,
                        c->author_id.buffer,
                        c->parent_comment_id,
                        c->content.buffer,
                        c->upvotes,
                        c->downvotes);
                    curCom = curCom->next;
                    i++;
                }

                printf("\n=== SOCIAL (len = %d) ===\n", length(listSocial));
                Node *curSoc = listSocial;
                i = 1;
                while (curSoc != NULL) {
                    Social *s = SOCIAL(curSoc);
                    printf("#%d: follower=%s, following=%s\n",
                        i,
                        s->follower_id.buffer,
                        s->following_id.buffer);
                    curSoc = curSoc->next;
                    i++;
                }

                printf("\n=== VOTING (len = %d) ===\n", length(listVoting));
                Node *curVote = listVoting;
                i = 1;
                while (curVote != NULL) {
                    Voting *v = VOTING(curVote);
                    printf("#%d: user=%s, target_type=%s, target_id=%s, vote_type=%s\n",
                        i,
                        v->user_id.buffer,
                        (v->target_type == POST ? "POST" : "COMMENT"),
                        v->target_id.buffer,
                        (v->vote_type == UPVOTE ? "UPVOTE" : "DOWNVOTE"));
                    curVote = curVote->next;
                    i++;
                }

            } else {
                printf("LOAD FAILED\n");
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