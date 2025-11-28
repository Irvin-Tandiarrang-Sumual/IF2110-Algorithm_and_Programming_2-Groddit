#include <stdio.h>
#include <sys/stat.h>
#include "../adt/include-all.h"

boolean saveComment(char* filename) {
    FILE *f = fopen(filename, "w");
    if (f == NULL) {
        printf("ERROR : FAILED TO OPEN %s\n", filename);
        return false;
    }

    fprintf(f, "comment_id,post_id,author_id,parent_comment_id,content,upvotes,downvotes\n");

    Node* temp = listComment;
    while (temp != NULL) {
        Comment *com = COMMENT(temp);
        fprintf(f,
            "%d,%s,%s,%d,\"%s\",%d,%d\n",
            com->comment_id,
            com->post_id.buffer,
            com->author_id.buffer,
            com->parent_comment_id,
            com->content.buffer,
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
        printf("ERROR : FAILED TO OPEN %s\n", filename);
        return false;
    }

    fprintf(f, "follower_id,following_id\n");

    Node* temp = listSocial;
    while (temp != NULL) {
        Social *soc = SOCIAL(temp);
        fprintf(f,
            "%s,%s\n",
            soc->follower_id.buffer,
            soc->following_id.buffer
        );
        temp = temp->next;
    }

    fclose(f);
    return true;
}

boolean saveSubgroddit(char* filename) {
    FILE *f = fopen(filename, "w");
    if (f == NULL) {
        printf("ERROR : FAILED TO OPEN %s\n", filename);
        return false;
    }

    fprintf(f, "subgroddit_id,name\n");

    Node* temp = listSubgroddit;
    while (temp != NULL) {
        Subgroddit *sub = SUBGRODDI(temp);
        fprintf(f,
            "%s,\"%s\"\n",
            sub->subgroddit_id.buffer,
            sub->name.buffer
        );
        temp = temp->next;
    }

    fclose(f);
    return true;
}

boolean saveVoting(char* filename) {
    FILE *f = fopen(filename, "w");
    if (f == NULL) {
        printf("ERROR : FAILED TO OPEN %s\n", filename);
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
        } else {
            target_string = "COMMENT";
        }

        if (v->vote_type == UPVOTE) {
            vote_string = "UPVOTE";
        } else {
            vote_string = "DOWNVOTE";
        }

        fprintf(f,
            "%s,%s,%s,%s\n",
            v->user_id.buffer,
            target_string,
            v->target_id.buffer,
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
        printf("ERROR : FAILED TO OPEN %s\n", filename);
        return false;
    }

    fprintf(f, "post_id,subgroddit_id,author_id,title,content,created_at,upvotes,downvotes\n");

    Node* temp = listPost;
    while (temp != NULL) {
        Post *p = POST(temp);
        fprintf(f,
            "%s,%s,%s,\"%s\",\"%s\",\"%s\",%d,%d\n",
            p->post_id.buffer,
            p->subgroddit_id.buffer,
            p->author_id.buffer,
            p->title.buffer,
            p->content.buffer,
            p->created_at.buffer,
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
        printf("ERROR : FAILED TO OPEN %s\n", filename);
        return false;
    }

    fprintf(f, "user_id,username,password,karma,created_at\n");

    Node* temp = listUser;
    while (temp != NULL) {
        User *u = USER(temp);
        fprintf(f,
            "%s,\"%s\",\"%s\",%d,\"%s\"\n",
            u->user_id.buffer,
            u->username.buffer,
            u->password.buffer,
            u->karma,
            u->created_at.buffer
        );
        temp = temp->next;
    }

    fclose(f);
    return true;
}



boolean SAVE() {
    char namaFolder[256];
    char folderPath[512];

    char pathComment[600];
    char pathSocial[600];
    char pathSubgroddit[600];
    char pathVoting[600];
    char pathPost[600];
    char pathUser[600];

    printf("Masukkan nama folder penyimpanan : ");

    STARTWORD(' ');

    if (EndWord) {
        printf("Input folder tidak valid.\n");
        return false;
    }

    char temp[256];
    temp[0] = '\0';

    boolean first = true;

    while (!EndWord) {
        char kata[256];

        if (first) {
            WordToString(currentWord, kata);
            string_concat(temp, sizeof(temp), kata);
            first = false;
        }
        else {
            WordToString(currentWord, kata);
            string_concat(temp, sizeof(temp), " ");
            string_concat(temp, sizeof(temp), kata);
        }

        
        ADVWORD(' ');
    }

    string_copyStringToString(namaFolder, sizeof(namaFolder), temp);

    folderPath[0] = '\0';
    string_concat(folderPath, sizeof(folderPath), "config/");
    string_concat(folderPath, sizeof(folderPath), namaFolder);

    struct stat st;
    if (stat(folderPath, &st) == -1) {
        printf("\nBelum terdapat %s. Akan dilakukan pembuatan %s terlebih dahulu.\n\n", namaFolder, namaFolder);
        printf("Mohon tunggu...\n");
        printf("1...\n");
        printf("2...\n");
        printf("3...\n\n");

        if (mkdir(folderPath, 0755) != 0) {
            printf("Gagal membuat folder %s.\n", namaFolder);
            return false;
        }

        printf("Folder %s sudah berhasil dibuat.\n\n", namaFolder);
    }

    printf("Anda akan melakukan penyimpanan di %s.\n\n", namaFolder);
    printf("Mohon tunggu...\n");
    printf("1...\n");
    printf("2...\n");
    printf("3...\n\n");

    pathComment[0] = '\0';
    string_concat(pathComment, sizeof(pathComment), folderPath);
    string_concat(pathComment, sizeof(pathComment), "/comment.csv");

    pathSocial[0] = '\0';
    string_concat(pathSocial, sizeof(pathSocial), folderPath);
    string_concat(pathSocial, sizeof(pathSocial), "/social.csv");

    pathSubgroddit[0] = '\0';
    string_concat(pathSubgroddit, sizeof(pathSubgroddit), folderPath);
    string_concat(pathSubgroddit, sizeof(pathSubgroddit), "/subgroddit.csv");

    pathVoting[0] = '\0';
    string_concat(pathVoting, sizeof(pathVoting), folderPath);
    string_concat(pathVoting, sizeof(pathVoting), "/voting.csv");

    pathPost[0] = '\0';
    string_concat(pathPost, sizeof(pathPost), folderPath);
    string_concat(pathPost, sizeof(pathPost), "/post.csv");

    pathUser[0] = '\0';
    string_concat(pathUser, sizeof(pathUser), folderPath);
    string_concat(pathUser, sizeof(pathUser), "/user.csv");

    boolean success =
        saveComment(pathComment) &&
        saveSocial(pathSocial) &&
        saveSubgroddit(pathSubgroddit) &&
        saveVoting(pathVoting) &&
        savePost(pathPost) &&
        saveUser(pathUser);

    if (success) {
        printf("Penyimpanan telah berhasil dilakukan!\n");
    } 
    else {
        printf("Penyimpanan gagal dilakukan!\n");
    }

    return success;
}