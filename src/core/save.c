#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include "../adt/include-all.h"
#include "../adt/security.h"

#define USER_PREFIX "USER"
#define POST_PREFIX "P"
#define COMMENT_PREFIX "C"
#define SUBGRODDIT_PREFIX "S"

char* intToID(char* idStart, int idInt) {
    int lenStart = 0;
    while (idStart[lenStart] != '\0') {
        lenStart++;
    }

    int totalLen = lenStart + 3 + 1;

    char* hasil = (char*) malloc(totalLen * sizeof(char));
    if (hasil == NULL) {
        return NULL;
    }

    snprintf(hasil, totalLen, "%s%03d", idStart, idInt);

    return hasil;
}

boolean saveComment(char* filename) {
    FILE* f = fopen(filename, "w");
    if (f == NULL) {
        printf("ERROR : FAILED TO OPEN %s\n", filename);
        return false;
    }

    fprintf(f, "comment_id,post_id,author_id,parent_comment_id,content,upvotes,downvotes\n");

    Node* temp = listComment;
    while (temp != NULL) {
        Comment* com = COMMENT(temp);

        char* postID = intToID(POST_PREFIX, com->post_id);
        char* authorID = intToID(USER_PREFIX, com->author_id);

        const char* postIDStr;
        if (postID != NULL) {
            postIDStr = postID;
        }
        else {
            postIDStr = "";
        }

        const char* authorIDStr;
        if (authorID != NULL) {
            authorIDStr = authorID;
        }
        else {
            authorIDStr = "";
        }

        fprintf(
            f,
            "%d,%s,%s,%d,\"%s\",%d,%d\n",
            com->comment_id,
            postIDStr,
            authorIDStr,
            com->parent_comment_id,
            com->content.buffer,
            com->upvotes,
            com->downvotes
        );

        if (postID) {
            free(postID);
        }
        if (authorID) {
            free(authorID);
        }

        temp = temp->next;
    }

    fclose(f);
    return true;
}

boolean saveSocial(char* filename) {
    FILE* f = fopen(filename, "w");
    if (f == NULL) {
        printf("ERROR : FAILED TO OPEN %s\n", filename);
        return false;
    }

    fprintf(f, "user_id,following_id\n");

    Node* temp = listSocial;
    while (temp != NULL) {
        Social* soc = SOCIAL(temp);

        char* followerID = intToID(USER_PREFIX, soc->follower_id);
        char* followingID = intToID(USER_PREFIX, soc->following_id);

        const char* followerIDStr;
        if (followerID != NULL) {
            followerIDStr = followerID;
        }
        else {
            followerIDStr = "";
        }

        const char* followingIDStr;
        if (followingID != NULL) {
            followingIDStr = followingID;
        }
        else {
            followingIDStr = "";
        }

        fprintf(
            f,
            "%s,%s\n",
            followerIDStr,
            followingIDStr
        );

        if (followerID) {
            free(followerID);
        }
        if (followingID) {
            free(followingID);
        }

        temp = temp->next;
    }

    fclose(f);
    return true;
}

boolean saveSubgroddit(char* filename) {
    FILE* f = fopen(filename, "w");
    if (f == NULL) {
        printf("ERROR : FAILED TO OPEN %s\n", filename);
        return false;
    }

    fprintf(f, "subgroddit_id,name\n");

    Node* temp = listSubgroddit;
    while (temp != NULL) {
        Subgroddit* sub = SUBGRODDI(temp);

        char* subID = intToID(SUBGRODDIT_PREFIX, sub->subgroddit_id);

        const char* subIDStr;
        if (subID != NULL) {
            subIDStr = subID;
        }
        else {
            subIDStr = "";
        }

        fprintf(
            f,
            "%s,\"%s\"\n",
            subIDStr,
            sub->name.buffer
        );

        if (subID) {
            free(subID);
        }

        temp = temp->next;
    }

    fclose(f);
    return true;
}

boolean saveVoting(char* filename) {
    FILE* f = fopen(filename, "w");
    if (f == NULL) {
        printf("ERROR : FAILED TO OPEN %s\n", filename);
        return false;
    }

    fprintf(f, "user_id,target_type,target_id,vote_type\n");

    Node* temp = listVoting;
    while (temp != NULL) {
        Voting* v = VOTING(temp);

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

        char* userID = intToID(USER_PREFIX, v->user_id);

        char* targetID = NULL;
        char targetIDBuf[32];

        if (v->target_type == POST) {
            targetID = intToID(POST_PREFIX, v->target_id);
        }
        else {
            snprintf(targetIDBuf, sizeof(targetIDBuf), "%d", v->target_id);
        }

        const char* userIDStr;
        if (userID != NULL) {
            userIDStr = userID;
        }
        else {
            userIDStr = "";
        }

        const char* targetIDStr;
        if (v->target_type == POST) {
            if (targetID != NULL) {
                targetIDStr = targetID;
            }
            else {
                targetIDStr = "";
            }
        }
        else {
            targetIDStr = targetIDBuf;
        }

        fprintf(
            f,
            "%s,%s,%s,%s\n",
            userIDStr,
            target_string,
            targetIDStr,
            vote_string
        );

        if (userID) {
            free(userID);
        }
        if (targetID) {
            free(targetID);
        }

        temp = temp->next;
    }

    fclose(f);
    return true;
}

boolean savePost(char* filename) {
    FILE* f = fopen(filename, "w");
    if (f == NULL) {
        printf("ERROR : FAILED TO OPEN %s\n", filename);
        return false;
    }

    fprintf(f, "post_id,subgroddit_id,author_id,title,content,created_at,upvotes,downvotes\n");

    Node* temp = listPost;
    while (temp != NULL) {
        Post* p = POST(temp);

        char* postID = intToID(POST_PREFIX, p->post_id);
        char* subgrodditID = intToID(SUBGRODDIT_PREFIX, p->subgroddit_id);
        char* authorID = intToID(USER_PREFIX, p->author_id);

        const char* postIDStr;
        if (postID != NULL) {
            postIDStr = postID;
        }
        else {
            postIDStr = "";
        }

        const char* subgrodditIDStr;
        if (subgrodditID != NULL) {
            subgrodditIDStr = subgrodditID;
        }
        else {
            subgrodditIDStr = "";
        }

        const char* authorIDStr;
        if (authorID != NULL) {
            authorIDStr = authorID;
        }
        else {
            authorIDStr = "";
        }

        fprintf(
            f,
            "%s,%s,%s,\"%s\",\"%s\",\"%s\",%d,%d\n",
            postIDStr,
            subgrodditIDStr,
            authorIDStr,
            p->title.buffer,
            p->content.buffer,
            p->created_at.buffer,
            p->upvotes,
            p->downvotes
        );

        if (postID) {
            free(postID);
        }
        if (subgrodditID) {
            free(subgrodditID);
        }
        if (authorID) {
            free(authorID);
        }

        temp = temp->next;
    }

    fclose(f);
    return true;
}

boolean saveUser(char* filename) {
    FILE* f = fopen(filename, "w");
    if (f == NULL) {
        printf("ERROR : FAILED TO OPEN %s\n", filename);
        return false;
    }

    fprintf(f, "user_id,username,password,karma,created_at\n");

    Node* temp = listUser;
    while (temp != NULL) {
        User* u = USER(temp);

        char* userID = intToID(USER_PREFIX, u->user_id);

        const char* userIDStr;
        if (userID != NULL) {
            userIDStr = userID;
        }
        else {
            userIDStr = "";
        }

        const char* createdAtStr;
        if (u->created_at != NULL) {
            createdAtStr = u->created_at;
        }
        else {
            createdAtStr = "";
        }

        fprintf(
            f,
            "%s,\"%s\",\"%s\",%d,\"%s\"\n",
            userIDStr,
            u->username.buffer,
            u->password.buffer,
            u->karma,
            createdAtStr
        );

        if (userID) {
            free(userID);
        }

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

    if (!success) {
        printf("Penyimpanan gagal dilakukan!\n");
        return false;
    }

    if (!saveSecurityMetadata(namaFolder)) {
        printf("Penyimpanan metadata keamanan gagal dilakukan!\n");
        return false;
    }

    if (encryptEnabled) {
        boolean berhasilEnkripsi = true;
        berhasilEnkripsi = berhasilEnkripsi && enkripsiFile(pathComment);
        berhasilEnkripsi = berhasilEnkripsi && enkripsiFile(pathSocial);
        berhasilEnkripsi = berhasilEnkripsi && enkripsiFile(pathSubgroddit);
        berhasilEnkripsi = berhasilEnkripsi && enkripsiFile(pathVoting);
        berhasilEnkripsi = berhasilEnkripsi && enkripsiFile(pathPost);
        berhasilEnkripsi = berhasilEnkripsi && enkripsiFile(pathUser);

        if (!berhasilEnkripsi) {
            printf("Penyimpanan gagal saat proses enkripsi file!\n");
            return false;
        }
    }

    printf("Penyimpanan telah berhasil dilakukan!\n");
    return true;
}
