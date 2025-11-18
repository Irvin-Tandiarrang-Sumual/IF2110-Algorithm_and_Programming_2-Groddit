#include "../adt/include-all.h"

boolean saveComment(char* filename) {
    FILE *f = fopen(filename, "w");
    if (f == NULL) {
        printf("ERROR : FAILED TO OPEN %s", filename);
        return false;
    }

    fprintf(f, "comment_id,post_id,author_id,parent_comment_id,content,upvotes,downvotes\n");

    Node* temp = listComment;
    while (temp != NULL) {
        Comment *com = COMMENT(temp);
        fprintf(f, 
            "%d,%s,%s,%d,\"%s\",%d,%d\n",
            com->comment_id,
            com->post_id.TabWord,
            com->author_id.TabWord,
            com->parent_comment_id,
            com->content.TabWord,
            com->upvotes,
            com->downvotes
        );
        temp = temp->next;
    }
    fclose(f);
    return true;
}

boolean saveSocial(char* filename) {
    FILE *f = fopen(filename, "w");
    if (f == NULL) {
        printf("ERROR : FAILED TO OPEN %s", filename);
        return false;
    }

    fprintf(f, "follower_id,following_id\n");

    Node* temp = listSocial;
    while (temp != NULL) {
        Social *soc = SOCIAL(temp);
        fprintf(f, 
            "%s,%s\n",
            soc->follower_id.TabWord,
            soc->following_id.TabWord
        );
        temp = temp->next;
    }

    fclose(f);
    return true;
}


boolean saveSubgroddit(char* filename) {
    FILE *f = fopen(filename, "w");
    if (f == NULL) {
        printf("ERROR : FAILED TO OPEN %s", filename);
        return false;
    }

    fprintf(f, "subgroddit_id,name\n");

    Node* temp = listSubgroddit;
    while (temp != NULL) {
        Subgroddit *sub = SUBGRODDI(temp);
        fprintf(f, 
            "%s,%s\n", 
            sub->subgroddit_id.TabWord,
            sub->name.TabWord
        );
        temp = temp->next;
    }

    fclose(f);
    return true;
}

boolean saveVoting(char* filename) {
    FILE *f = fopen(filename, "w");
    if (f == NULL) {
        printf("ERROR : FAILED TO OPEN %s", filename);
        return false;
    }

    fprintf(f, "user_id,target_type,target_id,vote_type\n");

    Node* temp = listVoting;
    while (temp != NULL) {
        Voting *v = VOTING(temp);


        char* target_string;
        char* vote_string;

        if (v->target_type == POST) {
            target_string = "POST";
        }
        else {
            target_string = "COMMENT";
        }

        if (v->vote_type == UPVOTE) {
            vote_string = "UPVOTE";
        }
        else {
            vote_string = "DOWNVOTE";
        }

        fprintf(f, 
            "%s,%s,%s,%s\n", 
            v->user_id.TabWord,
            target_string,
            v->target_id.TabWord,
            vote_string
        );
        temp = temp->next;
    }

    fclose(f);
    return true;
}

boolean savePost(char* filename) {
    FILE *f = fopen(filename, "w");
    if (f == NULL) {
        printf("ERROR : FAILED TO OPEN %s", filename);
        return false;
    }

    fprintf(f, "post_id,subgroddit_id,author_id,title,content,created_at,upvotes,downvotes\n");

    Node* temp = listPost;
    while (temp != NULL) {
        Post *p = POST(temp);
        fprintf(f, 
            "%s,%s,%s,\"%s\",\"%s\",%s,%d,%d\n", 
            p->post_id.TabWord,
            p->subgroddit_id.TabWord,
            p->author_id.TabWord,
            p->title.TabWord,
            p->content.TabWord,
            p->created_at.TabWord,
            p->upvotes,
            p->downvotes
        );
        temp = temp->next;
    }

    fclose(f);
    return true;
}

boolean saveUser(char* filename) {
    FILE *f = fopen(filename, "w");
    if (f == NULL) {
        printf("ERROR : FAILED TO OPEN %s", filename);
        return false;
    }

    fprintf(f, "user_id,username,password,karma,created_at\n");

    Node* temp = listUser;
    while (temp != NULL) {
        User *u = USER(temp);
        fprintf(f, 
            "%s,%s,%s,%d,%s\n", 
            u->user_id.TabWord,
            u->username.TabWord,
            u->password.TabWord,
            u->karma,
            u->created_at.TabWord
        );
        temp = temp->next;
    }

    fclose(f);
    return true;
}

boolean SAVE(char* foldername) {
    // char* path = "config/" + foldername; // tunggu mesin kata
    char* path = "config/data_config";
    if (mkdir(path, 0755) == -1) {
        printf("already exist or error");
    }
    boolean success = saveComment("config/data_config/comment.csv") && saveSocial("config/data_config/social.csv") && saveSubgroddit("config/data_config/subgroddit.csv") && saveVoting("config/data_config/voting.csv") && savePost("config/data_config/post.csv") && saveUser("config/data_config/user.csv");
    return true;
}