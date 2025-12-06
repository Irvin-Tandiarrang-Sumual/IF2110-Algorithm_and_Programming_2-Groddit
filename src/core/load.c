#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include "../adt/include-all.h"
#include "../adt/security.h"

extern boolean loggedIn;

int IDToInt(char* id) {
    if (id == NULL) {
        return -1;
    }

    int i = 0;
    while (id[i] != '\0' && (id[i] < '0' || id[i] > '9')) {
        i++;
    }

    int hasil = 0;
    while (id[i] >= '0' && id[i] <= '9') {
        hasil = hasil * 10 + (id[i] - '0');
        i++;
    }

    return hasil;
}

static void kataParseToCString(KataParse kata, char* hasil, int maxLength) {
    int n;

    if (kata.length < maxLength - 1) {
        n = kata.length;
    }
    else {
        n = maxLength - 1;
    }

    for (int i = 0; i < n; i++) {
        hasil[i] = kata.buffer[i];
    }
    hasil[n] = '\0';
}

static void dataStringFromKataParse(Data_string* string, KataParse kata) {
    char temp[N_MAX];
    kataParseToCString(kata, temp, N_MAX);
    copy(string, temp);
}

static char* cStringHeapFromKataParse(KataParse kata) {
    char temp[N_MAX];
    kataParseToCString(kata, temp, N_MAX);
    size_t len = strlen(temp);
    char* res = (char*) malloc(len + 1);
    if (res != NULL) {
        strcpy(res, temp);
    }
    return res;
}

static TargetType parseTargetType(KataParse kata) {
    char temp[N_MAX];
    kataParseToCString(kata, temp, N_MAX);

    int i = 0;
    while (temp[i] == ' ' || temp[i] == '\t' || temp[i] == '\r' || temp[i] == '\n') {
        i++;
    }

    if (temp[i] == 'P' || temp[i] == 'p') {
        return POST;
    }
    else {
        return COMMENT;
    }
}

static VoteType parseVoteType(KataParse kata) {
    char temp[N_MAX];
    kataParseToCString(kata, temp, N_MAX);

    int i = 0;
    while (temp[i] == ' ' || temp[i] == '\t' || temp[i] == '\r' || temp[i] == '\n') {
        i++;
    }

    if (temp[i] == 'U' || temp[i] == 'u') {
        return UPVOTE;
    }
    else {
        return DOWNVOTE;
    }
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

        char idBuf[N_MAX];

        kataParseToCString(currentKataParse, idBuf, N_MAX);
        temp.comment_id = IDToInt(idBuf);
        ADVKATAPARSE();

        kataParseToCString(currentKataParse, idBuf, N_MAX);
        temp.post_id = IDToInt(idBuf);
        ADVKATAPARSE();

        kataParseToCString(currentKataParse, idBuf, N_MAX);
        temp.author_id = IDToInt(idBuf);
        ADVKATAPARSE();

        temp.parent_comment_id = kataToIntParse(currentKataParse);
        ADVKATAPARSE();

        dataStringFromKataParse(&temp.content, currentKataParse);
        ADVKATAPARSE();

        temp.upvotes = kataToIntParse(currentKataParse);
        ADVKATAPARSE();

        temp.downvotes = kataToIntParse(currentKataParse);
        ADVKATAPARSE();

        Comment* hasil = (Comment*) malloc(sizeof(Comment));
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

        char idBuf[N_MAX];

        kataParseToCString(currentKataParse, idBuf, N_MAX);
        temp.follower_id = IDToInt(idBuf);
        ADVKATAPARSE();

        kataParseToCString(currentKataParse, idBuf, N_MAX);
        temp.following_id = IDToInt(idBuf);
        ADVKATAPARSE();

        Social* hasil = (Social*) malloc(sizeof(Social));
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

        char idBuf[N_MAX];

        kataParseToCString(currentKataParse, idBuf, N_MAX);
        temp.subgroddit_id = IDToInt(idBuf);
        ADVKATAPARSE();

        dataStringFromKataParse(&temp.name, currentKataParse);
        ADVKATAPARSE();
        trie_insert(trie[SUB].root, temp.name.buffer, NULL);

        Subgroddit* hasil = (Subgroddit*) malloc(sizeof(Subgroddit));
        *hasil = temp;
        push_back(&listSubgroddit, hasil);
        subItr++;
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

        char idBuf[N_MAX];

        kataParseToCString(currentKataParse, idBuf, N_MAX);
        temp.user_id = IDToInt(idBuf);
        ADVKATAPARSE();

        temp.target_type = parseTargetType(currentKataParse);
        ADVKATAPARSE();

        kataParseToCString(currentKataParse, idBuf, N_MAX);
        temp.target_id = IDToInt(idBuf);
        ADVKATAPARSE();

        temp.vote_type = parseVoteType(currentKataParse);
        ADVKATAPARSE();

        Voting* hasil = (Voting*) malloc(sizeof(Voting));
        *hasil = temp;
        push_back(&listVoting, hasil);
    }

    return true;
}

char* get_subgroddit_name(int id) {
    List p = listSubgroddit;
    
    while (p != NULL) {
        if (SUBGRODDI(p)->subgroddit_id == id) {
            return SUBGRODDI(p)->name.buffer;
        }
        p = p->next;
    }
    
    return NULL; 
}

int cmp_post_new_incr2(void* a, void* b) {
    Post* A = (Post*)a;
    Post* B = (Post*)b;
    return string_strcmp(A->created_at.buffer, B->created_at.buffer);
}

int cmp_post_new_decr2(void* a, void* b) {
    return cmp_post_new_incr2(b, a);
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

        char idBuf[N_MAX];

        kataParseToCString(currentKataParse, idBuf, N_MAX);
        temp.post_id = IDToInt(idBuf);
        ADVKATAPARSE();

        kataParseToCString(currentKataParse, idBuf, N_MAX);
        temp.subgroddit_id = IDToInt(idBuf);
        ADVKATAPARSE();

        kataParseToCString(currentKataParse, idBuf, N_MAX);
        temp.author_id = IDToInt(idBuf);
        ADVKATAPARSE();

        dataStringFromKataParse(&temp.title, currentKataParse);
        ADVKATAPARSE();

        dataStringFromKataParse(&temp.content, currentKataParse);
        trie_insert(trie[POSTS].root, temp.content.buffer, get_subgroddit_name(temp.subgroddit_id));
        ADVKATAPARSE();

        dataStringFromKataParse(&temp.created_at, currentKataParse);
        ADVKATAPARSE();

        temp.upvotes = kataToIntParse(currentKataParse);
        ADVKATAPARSE();

        temp.downvotes = kataToIntParse(currentKataParse);
        ADVKATAPARSE();

        Post* hasil = (Post*) malloc(sizeof(Post));
        *hasil = temp;
        push_back(&listPost, hasil);
        push(heapPostDes, hasil, (Comparator)cmp_post_new_incr2);
        push(heapPostAsc, hasil, (Comparator)cmp_post_new_decr2);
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

        char idBuf[N_MAX];

        kataParseToCString(currentKataParse, idBuf, N_MAX);
        temp.user_id = IDToInt(idBuf);
        ADVKATAPARSE();

        dataStringFromKataParse(&temp.username, currentKataParse);
        ADVKATAPARSE();
        trie_insert(trie[NAME].root, temp.username.buffer, NULL);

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

        /* ensure uID is initialized so array indexing by uID is valid */
        temp.uID = temp.user_id;

        User* hasil = (User*) malloc(sizeof(User));
        *hasil = temp;
        push_back(&listUser, hasil);
        userCount++;
    }

    return true;
}

static User* findUserById(int id) {
    List it = listUser;
    while (it != NULL) {
        User* u = USER(it);
        if (u != NULL && u->user_id == id) {
            return u;
        }
        it = it->next;
    }
    return NULL;
}

static void applySocialMappings() {
    List s = listSocial;
    while (s != NULL) {
        Social* so = SOCIAL(s);
        if (so != NULL) {
            User* follower = findUserById(so->follower_id);
            User* following = findUserById(so->following_id);
            if (follower != NULL && following != NULL) {
                /* guard bounds */
                if (follower->uID >= 0 && follower->uID < MAXUSER && following->uID >= 0 && following->uID < MAXUSER) {
                    follower->following[following->uID] = following;
                    following->follower[follower->uID] = follower;
                }
            }
        }
        s = s->next;
    }
}

boolean LOAD() {
    if (loggedIn) {
        printf("Anda harus keluar terlebih dahulu untuk melakukan perintah ini.\n\n");
        return false;
    }



    char namaFolder[256];
    char folderPath[512];

    char pathComment[600];
    char pathSocial[600];
    char pathSubgroddit[600];
    char pathVoting[600];
    char pathPost[600];
    char pathUser[600];

    if (initLoad) {
        printf("Masukkan folder konfigurasi untuk dimuat: ");
    } else {
        printf("Masukkan nama folder yang hendak dimuat.\n");
    }

    STARTWORD(' ');

    if (EndWord) {
        printf("Input folder tidak valid.\n\n");
        return false;
    }

    char temp[N_MAX];
    temp[0] = '\0';

    boolean first = true;

    while (!EndWord) {
        char kata[N_MAX];

        WordToString(currentWord, kata);

        if (first) {
            string_concat(temp, sizeof(temp), kata);
            first = false;
        }
        else {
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
        printf("\nTidak ada folder yang dimaksud!\n\n");
        return false;
    }

    if (!loadSecurityMetadata(namaFolder)) {
        printf("\nGagal load data keamanan\n\n");
        return false;
    }

    if (!initLoad) {
        printf("\nAnda akan melakukan pemuatan dari %s.\n\n", namaFolder);
        printf("Mohon tunggu...\n");
        printf("1...\n");
        printf("2...\n");
        printf("3...\n\n");
    }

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

    if (encryptEnabled) {
        boolean berhasilDekripsi = true;
        berhasilDekripsi = berhasilDekripsi && dekripsiFile(pathComment);
        berhasilDekripsi = berhasilDekripsi && dekripsiFile(pathSocial);
        berhasilDekripsi = berhasilDekripsi && dekripsiFile(pathSubgroddit);
        berhasilDekripsi = berhasilDekripsi && dekripsiFile(pathVoting);
        berhasilDekripsi = berhasilDekripsi && dekripsiFile(pathPost);
        berhasilDekripsi = berhasilDekripsi && dekripsiFile(pathUser);

        if (!berhasilDekripsi) {
            printf("Gagal dekripsi file\n\n");
            return false;
        }
    }

    listComment = NULL;
    listSocial = NULL;
    listSubgroddit = NULL;
    listVoting = NULL;
    listPost = NULL;
    listUser = NULL;
    userCount = 0;

    boolean success =
        loadComment(pathComment) &&
        loadSocial(pathSocial) &&
        loadSubgroddit(pathSubgroddit) &&
        loadVoting(pathVoting) &&
        loadPost(pathPost) &&
        loadUser(pathUser);

    if (success) {
        applySocialMappings();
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
            printf("Gagal enkripsi file\n\n");
        }
    }

    if (success) {
        if (initLoad) {
            printf("File konfigurasi berhasil dimuat!\n\n");
            initLoad = false;
        } else {
            printf("Pemuatan selesai!\n\n");
        }
    }
    else {
        printf("Pemuatan gagal!\n\n");
    }

    return success;
}
