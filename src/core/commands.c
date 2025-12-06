#include "../adt/commands.h"
#include "../adt/graph.h"
#include "../adt/mesinkata.h"
#include "../adt/adt-string.h"
#include "../adt/adt-sederhana.h"
#include "../adt/security.h"
#include "../main.h"
#include "../utils/algorithms.h"
#include "../adt/linked-list.h"
#include "../adt/content-moderation.h"
#include "../utils/interface.h"
#include <time.h>


// helper: bikin string "YYYY-MM-DD HH:MM:SS" dari time_t
static char *make_created_at_string(void) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    if (!t) return NULL;

    char *buf = malloc(20 * sizeof(char)); // "YYYY-MM-DD HH:MM:SS" + '\0' = 20
    if (!buf) return NULL;

    // format sama seperti di spesifikasi Post.created_at
    strftime(buf, 20, "%Y-%m-%d %H:%M:%S", t);
    return buf;
}

int cmp_post_new_incr(void* a, void* b);
int cmp_post_new_decr(void* a, void* b);
int cmp_post_hot_incr(void* a, void* b);
int cmp_post_hot_decr(void* a, void* b);

// ======================================= F01 =======================================
void handle_register() {
    if (loggedIn == true) {
        printf("Anda tidak dapat melakukan registrasi karena ");
        printf("telah login sebagai %s\n", curUser->username.buffer);
        return;
    }

    ADVWORD(' ');
    // Argumen berlebih
    if (!EndWord) {
        puts("Error: command REGISTER hanya menerima 1 parameter!");
        return;
    }

    puts("Masukkan username:");
    STARTWORD(' ');

    Word usernameInput = currentWord; 

    // Cek apakah terdapat trash value
    ADVWORD(' ');
    if (!EndWord) {
        printf("Error: Username tidak boleh ada spasi.\n");
        while (!EndWord) ADVWORD(' ');
        return;
    }
    
    // Cek apakah username sudah dipakai
    List check = listUser;
    while (check != NULL) {
        if (string_strcmp(USER(check)->username.buffer, usernameInput.TabWord) == 0) {
            printf("Maaf, username %s sudah terdaftar :(. Harap pilih username yang lain\n",
                   usernameInput.TabWord);
            return;
        }
        check = check->next;
    }

    // Password requirement
    puts("Masukkan kata sandi:");
    STARTWORD('\n');

    // Password validity check
    if (currentWord.Length < 8 || currentWord.Length > 20) {
        puts("Password tidak memenuhi kriteria!");
        puts("Panjang password harus diantara 8-20 karakter.");
        return;
    }

    char passwordFinal[64];

    if (hashingEnabled) {
        hashPasswordToString(currentWord.TabWord, passwordFinal, sizeof(passwordFinal));
    } 
    else {
        string_copyStringToString(passwordFinal, sizeof(passwordFinal), currentWord.TabWord);
    }

    // Successful register
    User *newUser = malloc(sizeof(User));
    if (newUser == NULL) {
        puts("Error: gagal mengalokasikan memori untuk user baru.");
        return;
    }

    userCount++;

    // buat created_at string
    char *created_at = make_created_at_string();

    *newUser = createUser(
        userCount,                 // user_id (int)
        usernameInput.TabWord,     // username (char*) → Data_string di createUser
        passwordFinal,             // password (char*) → Data_string di createUser
        0,                         // karma awal
        created_at                 // char* created_at (User.created_at)
    );

    trie_insert(trie[NAME].root, usernameInput.TabWord, NULL);
    push_back(&listUser, newUser);
    printf("Akun dengan username %s berhasil didaftarkan! "
           "Silahkan gunakan perintah LOGIN untuk mengakses fitur-fitur Groddit\n",
           usernameInput.TabWord);
}


void handle_login() {
    // Handle kasus jika sudah login
    if (loggedIn) {
        printf("Anda telah login sebagai %s\n", curUser->username.buffer);
        return;
    }

    ADVWORD(' ');
    // Argumen berlebih
    if (!EndWord) {
        puts("Error: command LOGIN hanya menerima 1 parameter!");
        return;
    }

    // Terima input username
    puts("Masukkan username:");
    STARTWORD(' ');

    Word usernameInput = currentWord;

    ADVWORD(' ');
    if (!EndWord) {
        printf("Error: Username tidak boleh ada spasi.\n");
        while (!EndWord) {
            ADVWORD(' ');
        }
        return;
    }

    // Cari user dalam list
    List t = listUser;
    while (t != NULL && string_strcmp(USER(t)->username.buffer, usernameInput.TabWord) != 0) {
        t = t->next;
    }

    if (t == NULL) {
        puts("Error: username tidak ditemukan!\n");
        return;
    }

    // Match password
    puts("Masukkan kata sandi:");
    STARTWORD('\n');

    if (verifyPassword(currentWord.TabWord, USER(t)->password.buffer, hashingEnabled)) {
        puts("\nLogin berhasil, selamat datang di Groddit!\n");
        loggedIn = true;
        curUser = USER(t);
    }
    else {
        puts("\nPassword yang diinput salah!\n");
    }
}


void handle_logout() {
    // Handle kasus belum login
    if (!loggedIn) {
        puts("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n");
        return;
    }

    ADVWORD(' ');
    if (!EndWord) {
        puts("Error: command LOGOUT tidak menerima parameter!");
        return;
    }

    // Logout
    curUser  = NULL;
    loggedIn = false;
    printf("Logout Berhasil, Sampai Jumpa!\n");
}

void handle_quit() {
    ADVWORD(' ');
    if (!EndWord) {
        puts("Error: command QUIT tidak menerima parameter!");
        return;
    }
    puts("Anda telah keluar dari program Groddit.\n");
    exit(0);
}

void handle_profile() {
    // Get input name
    ADVWORD(' ');
    if (EndWord) {
        puts("Error: command PROFILE memerlukan input username!");
        puts("PROFILE [USERNAME]");
        return;
    }
    Word name = currentWord;
    ADVWORD(' ');
    if (!EndWord) {
        puts("Error : command PROFILE hanya menerima 1 parameter!");
        puts("PROFILE [USERNAME]");
        return;   
    }

    // Find user name in list
    List l = listUser;
    while (l != NULL && string_strcmp(USER(l)->username.buffer, name.TabWord) != 0) {
        l = l->next;
    }
    if (l == NULL) {
        printf("Tidak ada pengguna dengan username %s. Harap periksa masukan Anda!\n",
               name.TabWord);
        return;
    }

    // Display profile user
    printf("USER PROFILE: %s\n", USER(l)->username.buffer);
    printf("---------------------\n");
    printf("ID: %d\n", USER(l)->user_id);
    printf("Karma: %d\n", USER(l)->karma);

    if (USER(l)->created_at != NULL) {
        printf("Account Created: %s\n", USER(l)->created_at);
    } else {
        printf("Account Created: (tidak diketahui)\n");
    }
 
    List userPosts = NULL;
    Node *pp = listPost;
    while (pp != NULL) {
        if (POST(pp)->author_id == USER(l)->user_id) {
            Post *pcopy = malloc(sizeof(Post));
            if (pcopy != NULL) {
                *pcopy = *POST(pp);
                push_back(&userPosts, pcopy);
            }
        }
        pp = pp->next;
    }

    int postsCount = length(userPosts);

    int commentsCount = 0;
    Address ccur = listComment;
    while (ccur != NULL) {
        if (COMMENT(ccur)->author_id == USER(l)->user_id) commentsCount++;
        ccur = ccur->next;
    }

    int followersCount = 0, followingCount = 0;
    Address s = listSocial;
    while (s != NULL) {
        Social *so = SOCIAL(s);
        if (so->following_id == USER(l)->user_id) followersCount++; 
        if (so->follower_id == USER(l)->user_id) followingCount++; 
        s = s->next;
    }

    printf("Posts: %d\n", postsCount);
    printf("Comments: %d\n", commentsCount);
    printf("Followers: %d\n", followersCount);
    printf("Following: %d\n", followingCount);

    if (curUser != NULL && curUser->following[USER(l)->uID] != NULL) {
        printf("\nAnda mengikuti pengguna ini.\n");
    } else {
        printf("\nAnda tidak mengikuti pengguna ini.\n");
    }

    // Tampilkan post terbaru milik user (menggunakan userPosts yang sudah dikumpulkan)
    if (userPosts == NULL) {
        printf("Post Terbaru:\nTidak ada post dari pengguna ini.\n");
        return;
    }

    list_sort(&userPosts, cmp_post_new_decr);

    printf("Post Terbaru:\n");
    int idx = 1;
    Node *qq = userPosts;
    while (qq != NULL && idx <= 3) { 
        Post *ppost = POST(qq);
        printf("%d. [%s] %s (%d↑)\n", idx,
               find_subgroddit_name_by_id(ppost->subgroddit_id),
               ppost->title.buffer,
               ppost->upvotes);
        printf("posted: %s\n", ppost->created_at.buffer);
        idx++;
        qq = qq->next;
    }
    printf("---------------------\n");

    Address cur = userPosts;
    while (cur != NULL) {
        Address next = cur->next;
        if (cur->info != NULL) free(cur->info);
        free(cur);
        cur = next;
    }

}

// =================================== POST (F5) =================================== //
void handle_post() {
    // Command : POST;
    if (!loggedIn) {
        printf("Anda belum login! Silahkan login terlebih dahulu.\n");
        return;
    }

    printf("Masukkan nama Subgroddit: ");

    STARTWORD(' ');
    // cek di list subgroddit ada atau engga
    Word subgrodditName = currentWord;

    ADVWORD(' ');
    if (!EndWord) {
        puts("Error : command POST tidak menerima parameter!");
        puts("POST");
        return;
    }
    int subgroddit_id = find_subgroddit_id_by_name(subgrodditName.TabWord);
    // -1 not found
    if (subgroddit_id == -1) {
        // kalo ga ada minta buat dulu
        printf("Subgroddit %s belum ditemukan!\nGunakan perintah CREATE_SUBGRODDIT terlebih dahulu untuk membuatnya\n", subgrodditName.TabWord);
        return;
    }

    List bWord = NULL;
    printf("Masukkan judul post: ");
    Data_string postTitle;
    START();
    InputToDataString(&postTitle);
    boolean cleanTitle = true;
    cleanTitle = cleanTitle && verifyContent(&bWord, postTitle);

    printf("Masukkan konten post: ");
    Data_string postContent;
    START();
    InputToDataString(&postContent);
    boolean cleanContent = true;
    cleanContent = cleanContent && verifyContent(&bWord, postContent);

    if (!(cleanContent && cleanTitle)) {
        printModerated(bWord, "Post");
        return;
    }    

    int postID = new_post_id();

    // sisa masukkan ke list post
    Post *newData = malloc(sizeof(Post));
    if (newData == NULL) {
        printf("Error: gagal mengalokasikan memori untuk post.\n");
        return;
    }
    *newData = createPost(postID, subgroddit_id, curUser->user_id, postTitle.buffer,
        postContent.buffer, make_created_at_string(), 0, 0);
    
    // pesan sukses
    printf("Post berhasil dibuat dengan ID : [P%03d] di Subgroddit %s!\n", postID, subgrodditName.TabWord);

    push_back(&listPost, newData);
    trie_insert(trie[POSTS].root, postContent.buffer, subgrodditName.TabWord);
    push(heapPostDes, newData, (Comparator)cmp_post_new_incr);
    push(heapPostAsc, newData, (Comparator)cmp_post_new_decr);
}

int cmp_post_new_incr(void* a, void* b) {
    Post* A = (Post*)a;
    Post* B = (Post*)b;
    return string_strcmp(A->created_at.buffer, B->created_at.buffer);
}

int cmp_post_new_decr(void* a, void* b) {
    return cmp_post_new_incr(b, a);
}

int cmp_post_hot_incr(void* a, void* b) {
    Post* A = (Post*)a;
    Post* B = (Post*)b;

    int scoreA = A->upvotes - A->downvotes;
    int scoreB = B->upvotes - B->downvotes;

    return scoreA - scoreB;
}

int cmp_post_hot_decr(void* a, void* b) {
    return cmp_post_hot_incr(b, a);
}



void handle_view_post() {
    // Command : VIEW_POST [POST_ID];
    if (!loggedIn) {
        printf("Anda belum login! Silahkan login terlebih dahulu.\n");
        return;
    }

    ADVWORD(' ');
    if (EndWord) {
        printf("Error: command VIEW_POST [POST_ID] hanya menerima 1 parameter!\n");
        printf("VIEW_POST [POST_ID]\n");
        return;
    }

    Word postID = currentWord;
    int  pID    = getIDVal(postID);

    ADVWORD(' ');
    if (!EndWord) {
        printf("Error: command VIEW_POST [POST_ID] hanya menerima 1 parameter!\n");
        printf("VIEW_POST [POST_ID]\n");
        return;
    }

    // Cek dulu post dengan id tersebut ada atau engga
    List postNode = listPost;
    while (postNode != NULL) {
        if (POST(postNode)->post_id == pID) break;
        postNode = postNode->next;
    }

    // Post tidak ditemukan
    if (postNode == NULL) {
        printf("Post dengan ID %s tidak ditemukan!\n", postID.TabWord);
        return;
    }

    // tampilin post
    print_post(POST(postNode)->subgroddit_id, POST(postNode)->title.buffer,
                POST(postNode)->author_id, POST(postNode)->created_at.buffer, POST(postNode)->content.buffer,
                POST(postNode)->upvotes, POST(postNode)->downvotes);

    // tampilin komentar
    print_comments_for_post(POST(postNode)->post_id);
}

void handle_delete_post() {
    // Command : DELETE_POST [POST_ID];
    if (!loggedIn) {
        printf("Anda belum login! Silahkan login terlebih dahulu.\n");
        return;
    }

    ADVWORD(' ');
    if (EndWord) {
        printf("Error: command DELETE_POST [POST_ID] hanya menerima 1 parameter!\n");
        printf("DELETE_POST [POST_ID]\n");
        return;
    }

    Word postID = currentWord;
    int  pID    = getIDVal(postID);

    ADVWORD(' ');

    if (!EndWord) {
        printf("Error: command DELETE_POST [POST_ID] hanya menerima 1 parameter!\n");
        printf("DELETE_POST [POST_ID]\n");
        return;
    }

    // Cek dulu post dengan id tersebut ada atau engga
    List postNode = listPost;
    while (postNode != NULL) {
        if (POST(postNode)->post_id == pID) break;
        postNode = postNode->next;
    }

    // Post tidak ditemukan
    if (postNode == NULL) {
        printf("Post dengan ID %s tidak ditemukan!\n", postID.TabWord);
        return;
    }

    // Cek pemiliknya atau bukan
    // Post ditemukan dan post bukan milik user
    if (POST(postNode)->author_id != curUser->user_id) {
        printf("Anda tidak dapat menghapus post yang diunggah orang lain\n");
        return;
    }

    // Ditemukan dan milik current user
    printf("Apakah Anda yakin ingin menghapus post [P%03d]\n\"%s\"?(Y/N) ", 
        pID, POST(postNode)->content.buffer);

    // Konfirmasi Y/N
    STARTWORD(' '); // ni bener buat minta lagi(?)
    Word confimation = currentWord;
    if (string_strcmp(confimation.TabWord, "N") == 0 || string_strcmp(confimation.TabWord, "n") == 0 ) {
        printf("Post tidak jadi dihapus\n");
        return;
    } else if (string_strcmp(confimation.TabWord, "Y") == 0 || string_strcmp(confimation.TabWord, "y") == 0) {
        // Hapus post
        delete_post_by_id(&listPost, pID);

        // Hapus semua komen yang related juga
        delete_all_comments_by_post_id(&listComment, pID);

        // Pesan berhasil dihapus
        printf("Post [P%03d] dan seluruh komentar terkait berhasil dihapus!\n", pID);
        return;
    } else {
        printf("Input Anda tidak valid, silahkan mulai delete dari awal\n");
        return;
    }
}

// =================================== COMMENT (F-07) ===================================

void handle_comment() {
    // Command : COMMENT [POST_ID] [COMMENT_ID];
    if (!loggedIn) {
        printf("Anda belum login! Silahkan login terlebih dahulu.\n");
        return;
    }

    ADVWORD(' ');
    if (EndWord) {
        printf("Error: command COMMENT [POST_ID] [COMMENT_ID] hanya menerima 2 parameter!\n");
        printf("COMMENT [POST_ID] [COMMENT_ID]\n");
        return;
    }

    // Ambil post ID
    Word postID = currentWord;
    int pID = getIDVal(postID);

    ADVWORD(' ');
    if (EndWord) {
        printf("Error: command COMMENT [POST_ID] [COMMENT_ID] hanya menerima 2 parameter!\n");
        printf("COMMENT [POST_ID] [COMMENT_ID]\n");
        return;
    }
    
    // ambil comment id
    Word parrentCommentID = currentWord;
    int pcID = getIDVal(parrentCommentID); // calon parent comment id

    ADVWORD(' ');
    if (!EndWord) {
        printf("Error: command COMMENT [POST_ID] [COMMENT_ID] hanya menerima 2 parameter!\n");
        printf("COMMENT [POST_ID] [COMMENT_ID]\n");
        return;
    }

    // cek apakah post dengan id terkait ada
    // Cek dulu post dengan id tersebut ada atau engga
    List postNode = listPost;
    while (postNode != NULL) {
        if (POST(postNode)->post_id == pID) break;
        postNode = postNode->next;
    }

    // Post tidak ditemukan
    if (postNode == NULL) {
        printf("Post dengan ID %s tidak ditemukan!\n", postID.TabWord);
        return;
    }

    // kalo bukan -1, perlu cek dulu komennya ada atau engga
    if (pcID != -1) {
        // ga ada
        if (!is_comment_exists(pID, pcID)) {
            printf("Tidak terdapat comment dengan ID!%s\n", parrentCommentID.TabWord);
            return;
        }
    }

    List bWord = NULL;
    boolean clean = true;
    printf("Masukkan isi komentar: ");
    Data_string commentContent;
    START();
    InputToDataString(&commentContent);
    clean = clean && verifyContent(&bWord, commentContent);

    if (!clean) {
        printModerated(bWord, "Komentar");
        return;
    }


    // sisa masukkan ke list comment
    Comment *newData = malloc(sizeof(Comment));
    if (newData == NULL) {
        printf("Error: gagal mengalokasikan memori untuk post.\n");
        return;
    }
    *newData = createComment(new_comment_id(), pID, curUser->user_id, pcID, commentContent.buffer, 0, 0);
    // pesan sukses
    printf("Komentar berhasil ditambahkan ke post [P%03d].\n", pID);

    push_back(&listComment, newData);

}

void handle_delete_comment() {
    if (!loggedIn) {
        printf("Anda belum login! Silahkan login terlebih dahulu.\n");
        return;
    }

    ADVWORD(' ');
    if (EndWord) {
        printf("Error: command DELETE_COMMENT [POST_ID] [COMMENT_ID] hanya menerima 2 parameter!\n");
        printf("DELETE_COMMENT [POST_ID] [COMMENT_ID]\n");
        return;
    }

    // Ambil post ID
    Word postID = currentWord;
    int pID = getIDVal(postID);

    ADVWORD(' ');
    if (EndWord) {
        printf("Error: command DELETE_COMMENT [POST_ID] [COMMENT_ID] hanya menerima 2 parameter!\n");
        printf("DELETE_COMMENT [POST_ID] [COMMENT_ID]\n");
        return;
    }
    
    // ambil comment id
    Word commentID = currentWord;
    int cID = getIDVal(commentID); 

    ADVWORD(' ');
    if (!EndWord) {
        printf("Error: command DELETE_COMMENT [POST_ID] [COMMENT_ID] hanya menerima 2 parameter!\n");
        printf("DELETE_COMMENT [POST_ID] [COMMENT_ID]\n");
        return;
    }

    // cek apakah post dengan id terkait ada
    // Cek dulu post dengan id tersebut ada atau engga
    List postNode = listPost;
    while (postNode != NULL) {
        if (POST(postNode)->post_id == pID) break;
        postNode = postNode->next;
    }

    // Post tidak ditemukan
    if (postNode == NULL) {
        printf("Post dengan ID %s tidak ditemukan!\n", postID.TabWord);
        return;
    }

    // ambil komen yang mau dihapus
    List commentNode = listComment;
    while (commentNode != NULL) {
        if (COMMENT(commentNode)->comment_id == cID) break;
        commentNode = commentNode->next;
    }
    
    // cek yang mo dihapus idnya bener ga
    if (commentNode == NULL) {
        printf("Comment dengan ID %s tidak ditemukan!\n", commentID.TabWord);
        return;
    }

    // cek pemiliknya atau bukan
    if (COMMENT(commentNode)->author_id != curUser->user_id) {
        printf("Anda tidak dapat menghapus comment yang dibuat pengguna lain\n");
        return;
    }

    // langsung hapus
    delete_comment(commentNode);
    printf("Komentar #%d dan semua reply di bawahnya berhasil dihapus.\n", cID);
}

// ================================= SUBGRODDIT =================================
void handle_create_subgroddit() {
    if (EndWord) {
        // Tidak ada nama setelah CREATE_SUBGRODDIT
        invalidFunction("Nama Subgroddit tidak boleh kosong\n");
        return;
    }

    ADVWORD(' ');  // baca NAME

    if (EndWord) {
        invalidFunction("Nama Subgroddit tidak boleh kosong\n");
        return;
    }

    char name[NMax + 1];
    WordToString(currentWord, name);

    // Pastikan sudah habis sampai ';'
    while (!EndWord) {
        ADVWORD(' ');
    }

    // Validasi prefix "r/"
    if (name[0] != 'r' || name[1] != '/' || name[2] == '\0') {
        printf("Nama Subgroddit harus diawali dengan \"r/\".\n");
        return;
    }

    // Cek apakah sudah ada
    Subgroddit *existing = find_subgroddit_by_name(listSubgroddit, name);
    if (existing != NULL) {
        printf("Subgroddit %s sudah ada!\n", name);
        printf("Gunakan nama lain untuk Subgroddit baru.\n");
        return;
    }

    // Buat ID baru dan Subgroddit baru
    int id = new_subgroddit_id();
    Subgroddit *s = createSubgroddit(id, name);
    push_back(&listSubgroddit, s);
    trie_insert(trie[SUB].root, name, NULL);

    printf("Subgroddit %s berhasil dibuat!\n", name);
    printf("Kamu dapat mulai membuat post di dalamnya dengan perintah POST.\n");
}

void handle_view_subgroddit() {
    Data_string subName, mode, order;

    ADVWORD(' ');
    if (EndWord) {
        invalidFunction("Format perintah VIEW_SUBGRODDIT kurang argumen\n");
        return;
    }
    string_copyStringToString(subName.buffer, MAX_SIZE, currentWord.TabWord);
    subName.length = currentWord.Length;

    ADVWORD(' ');
    if (EndWord) {
        invalidFunction("Format perintah VIEW_SUBGRODDIT kurang argumen\n");
        return;
    }
    string_copyStringToString(mode.buffer, MAX_SIZE, currentWord.TabWord);
    mode.length = currentWord.Length;

    ADVWORD(' ');
    if (EndWord) {
        invalidFunction("Format perintah VIEW_SUBGRODDIT kurang argumen\n");
        return;
    }
    string_copyStringToString(order.buffer, MAX_SIZE, currentWord.TabWord);
    order.length = currentWord.Length;

    while (!EndWord) {
        ADVWORD(' ');
    }

    Subgroddit* SG = find_subgroddit_by_name(listSubgroddit, subName.buffer);
    if (SG == NULL) {
        printf("Subgroddit %s tidak ditemukan!\n", subName.buffer);
        printf("Gunakan perintah CREATE_SUBGRODDIT untuk membuatnya terlebih dahulu.\n");

        return;
    }

    if (string_strcmp(mode.buffer, "HOT") != 0 &&
        string_strcmp(mode.buffer, "NEW") != 0) {

        printf("Mode %s tidak dikenali!\n", mode.buffer);
        printf("Gunakan HOT atau NEW sebagai mode yang valid.\n");
        return;
    }

    if (string_strcmp(order.buffer, "INCR") != 0 && string_strcmp(order.buffer, "DECR") != 0) {
        printf("Urutan %s tidak dikenali!\n", order.buffer);
        printf("Gunakan INCR atau DECR sebagai urutan yang valid.\n");
        return;
    }

    List filtered = NULL;
    Node* p = listPost;

    while (p != NULL) {
        Post* post = POST(p);
        if (post->subgroddit_id == SG->subgroddit_id)
            push_back(&filtered, post); // pointer ke post, tidak membuat salinan
        p = p->next;
    }
    
    int (*cmp)(void*, void*) = NULL;

    if (string_strcmp(mode.buffer, "HOT") == 0) {
        if (string_strcmp(order.buffer, "INCR") == 0) {
            cmp =cmp_post_hot_incr;
        } 
        else {
            cmp = cmp_post_hot_decr;
        }
    } 
    else {
        if (string_strcmp(order.buffer, "INCR") == 0) {
            cmp = cmp_post_new_incr;
        } 
        else {
            cmp = cmp_post_new_decr;
        }
    }

    list_sort(&filtered, cmp);

    printf("══════════════════════════════════════\n");
    printf("%s — %s %s\n", subName.buffer, mode.buffer, order.buffer);
    printf("══════════════════════════════════════\n");

    Node* q = filtered;
    int idx = 1;

    while (q != NULL) {
        Post* post = POST(q);
        printf("%d. [%d] %s (%d↑ %d↓)\n",
            idx,
            post->post_id,
            post->title.buffer,
            post->upvotes,
            post->downvotes);
        q = q->next;
        idx++;
    }

    printf("══════════════════════════════════════\n");


}


// =================================== VOTING ===================================
void handle_upvote_post() {
    if (!loggedIn) {
        printf("Anda belum login! Silahkan login terlebih dahulu.\n");
        return;
    }

    ADVWORD(' ');
    if (EndWord) {
        puts("Error: command UPVOTE_POST hanya menerima 1 parameter!");
        puts("UPVOTE_POST [POST_ID]");
        return;
    }

    Word postID = currentWord;
    int  pID    = getIDVal(postID);

    ADVWORD(' ');
    if (!EndWord) {
        puts("Error: command UPVOTE_POST hanya menerima 1 parameter!");
        puts("UPVOTE_POST [POST_ID]");
        return;
    }

    // Cek apakah post sudah ada
    List postNode = listPost;
    while (postNode != NULL) {
        if (POST(postNode)->post_id == pID) break;
        postNode = postNode->next;
    }

    // Post tidak ditemukan
    if (postNode == NULL) {
        printf("Post dengan ID %s tidak ditemukan!\n", postID.TabWord);
        return;
    }

    // Post ditemukan dan post adalah milik user
    if (POST(postNode)->author_id == curUser->uID) {
        puts("Anda tidak dapat memberikan vote pada post Anda sendiri!");
        return;
    }

    User* pAuthor = NULL;
    List lUser = listUser;
    while (lUser != NULL) {
        if (USER(lUser)->user_id == POST(postNode)->author_id) {
            pAuthor = USER(lUser);
            break;
        }
        lUser = lUser->next;
    }

    // Cek apakah sudah melakukan voting
    List v = listVoting;
    while (v != NULL) {
        if (VOTING(v)->target_id   == pID &&
            VOTING(v)->user_id     == curUser->uID &&
            VOTING(v)->target_type == POST) {

            if (VOTING(v)->vote_type == UPVOTE) {
                printf("Anda sudah memberikan upvote pada post [P%03d]\n",
                       VOTING(v)->target_id);
            } else {
                POST(postNode)->downvotes -= 1;
                POST(postNode)->upvotes   += 1;
                VOTING(v)->vote_type       = UPVOTE;
                printf("Vote Anda pada post [P%03d] berhasil diubah menjadi upvote.\n",
                       VOTING(v)->target_id);
                if (pAuthor != NULL) pAuthor->karma += 2;
            }
            return;
        }
        v = v->next;
    }

    // User belum pernah voting post ini
    POST(postNode)->upvotes += 1;
    Voting *newData = malloc(sizeof(Voting));
    if (newData == NULL) {
        puts("Error: gagal mengalokasikan memori untuk voting.");
        return;
    }
    *newData = createVoting(curUser->uID, POST, pID, UPVOTE);
    push_back(&listVoting, newData);
    if (pAuthor != NULL) pAuthor->karma += 1;
    printf("Berhasil memberikan upvote pada post [P%03d].\n", pID);
}

void handle_downvote_post() {
    if (!loggedIn) {
        printf("Anda belum login! Silahkan login terlebih dahulu.\n");
        return;
    }

    ADVWORD(' ');
    if (EndWord) {
        puts("Error: command DOWNVOTE_POST hanya menerima 1 parameter!");
        puts("DOWNVOTE_POST [POST_ID]");
        return;
    }

    Word postID = currentWord;
    int  pID    = getIDVal(postID);

    ADVWORD(' ');
    if (!EndWord) {
        puts("Error: command DOWNVOTE_POST hanya menerima 1 parameter!");
        puts("DOWNVOTE_POST [POST_ID]");
        return;
    }

    // Cek apakah post sudah ada
    List postNode = listPost;
    while (postNode != NULL) {
        if (POST(postNode)->post_id == pID) break;
        postNode = postNode->next;
    }

    // Post tidak ditemukan
    if (postNode == NULL) {
        printf("Post dengan ID %s tidak ditemukan!\n", postID.TabWord);
        return;
    }

    // Post ditemukan dan post adalah milik user
    if (POST(postNode)->author_id == curUser->uID) {
        puts("Anda tidak dapat memberikan vote pada post Anda sendiri!");
        return;
    }

    User* pAuthor = NULL;
    List lUser = listUser;
    while (lUser != NULL) {
        if (USER(lUser)->user_id == POST(postNode)->author_id) {
            pAuthor = USER(lUser);
            break;
        }
        lUser = lUser->next;
    }

    // Cek apakah sudah melakukan voting
    List v = listVoting;
    while (v != NULL) {
        if (VOTING(v)->target_id   == pID &&
            VOTING(v)->user_id     == curUser->uID &&
            VOTING(v)->target_type == POST) {

            if (VOTING(v)->vote_type == DOWNVOTE) {
                printf("Anda sudah memberikan downvote pada post [P%03d]\n",
                       VOTING(v)->target_id);
            } else {
                POST(postNode)->downvotes += 1;
                POST(postNode)->upvotes   -= 1;
                VOTING(v)->vote_type       = DOWNVOTE;
                printf("Vote Anda pada post [P%03d] berhasil diubah menjadi downvote.\n",
                       VOTING(v)->target_id);
                if (pAuthor != NULL) pAuthor->karma -= 2;
            }
            return;
        }
        v = v->next;
    }

    Voting *newData = malloc(sizeof(Voting));
    if (newData == NULL) {
        puts("Error: gagal mengalokasikan memori untuk voting.");
        return;
    }
    *newData = createVoting(curUser->uID, POST, pID, DOWNVOTE);
    push_back(&listVoting, newData);
    POST(postNode)->downvotes += 1;
    if (pAuthor != NULL) pAuthor->karma -= 1;
    printf("Berhasil memberikan downvote pada post [P%03d].\n", pID);
}

void handle_upvote_comment() {
    if (!loggedIn) {
        printf("Anda belum login! Silahkan login terlebih dahulu.\n");
        return;
    }

    ADVWORD(' ');
    if (EndWord) {
        puts("Error: command UPVOTE_COMMENT menerima 2 parameter!");
        puts("UPVOTE_COMMENT [POSTID] [COMMENTIDX]");
        return;
    }

    Word postID = currentWord;
    if( postID.Length != 4 || postID.TabWord[0] != 'P' ){
        puts("Error: Post ID tidak valid");
        return;
    }
    int cID = getIDVal(postID);

    ADVWORD(' ');
    if (EndWord) {
        puts("Error: command UPVOTE_COMMENT menerima 2 parameter!");
        puts("UPVOTE_COMMENT [POSTID] [COMMENTIDX]");
        return;
    }
    
    Word commentID = currentWord;
    if( IsAllDigit(commentID) == 0 ) {
        puts("Error: Comment ID harus bertipe integer");
        return;
    }
    unsigned char valid;
    int idx = WordToInt(commentID, &valid);
    
    ADVWORD(' ');
    if (!EndWord) {
        puts("Error: command UPVOTE_COMMENT hanya menerima 2 parameter!");
        puts("UPVOTE_COMMENT [POSTID] [COMMENTIDX]");
        return;
    }

    List it = listPost;
    int postFound = 0;
    while(it != NULL){
        if( POST(it)->post_id == cID ) {
            postFound = 1;
            break;
        }
        it = it->next;
    }

    if( !postFound ) { 
        printf("Postingan dengan id P%03d tidak ditemukan!\n", cID);
        return;
    }

    List temp = NULL;
    it = listComment;
    while( it != NULL ){
        if( COMMENT(it)->post_id == cID ){
            Comment* newComment = malloc(sizeof(Comment));
            *newComment = *COMMENT(it);
            push_back(&temp, newComment);
        }
        it = it->next;
    }

    if( idx > length(temp) || idx <= 0 ) {
        printf("Post P%03d hanya memiliki %d comments!\n", cID, length(temp));
        clear_list(&temp);
        return;
    }

    it = temp;
    int cnt = 1;
    while(cnt < idx && it != NULL){
        it = it->next;
        cnt++;
    }
    int comID = COMMENT(it)->comment_id;
    int authID = COMMENT(it)->author_id;

    List commentNode = listComment;
    while (commentNode != NULL) {
        if (COMMENT(commentNode)->comment_id == comID) break;
        commentNode = commentNode->next;
    }

    if (commentNode == NULL) {
        printf("Comment dengan ID %d tidak ditemukan!\n", comID);
        clear_list(&temp);
        return;
    }

    if (COMMENT(commentNode)->author_id == curUser->uID) {
        puts("Anda tidak dapat memberikan vote pada komentar Anda sendiri!");
        clear_list(&temp);
        return;
    }

    User* pUser = NULL;
    it = listUser;
    while( it != NULL ){
        if( USER(it)->user_id == authID ){
            pUser = USER(it);
            break;
        }
        it = it->next;
    }

    List v = listVoting;
    while (v != NULL) {
        if (VOTING(v)->target_id   == comID &&
            VOTING(v)->user_id     == curUser->uID &&
            VOTING(v)->target_type == COMMENT) {

            if (VOTING(v)->vote_type == UPVOTE) {
                printf("Anda sudah memberikan upvote pada komentar #%d di post [P%03d]\n",
                       idx,
                       cID);
            } else {
                COMMENT(commentNode)->upvotes   += 1;
                COMMENT(commentNode)->downvotes -= 1;
                VOTING(v)->vote_type             = UPVOTE;
                printf("Vote Anda pada komentar #%d di post [P%03d] berhasil diubah menjadi upvote.\n",
                        idx,
                        cID);
                if(pUser != NULL) pUser->karma = pUser->karma + 2; 
            }
            clear_list(&temp);
            return;
        }
        v = v->next;
    }

    Voting *newData = malloc(sizeof(Voting));
    if (newData == NULL) {
        puts("Error: gagal mengalokasikan memori untuk voting.");
        clear_list(&temp);
        return;
    }
    *newData = createVoting(curUser->uID, COMMENT, comID, UPVOTE);
    push_back(&listVoting, newData);
    
    COMMENT(commentNode)->upvotes += 1;
    if(pUser != NULL) pUser->karma = pUser->karma + 1;

    printf("Anda berhasil memberikan upvote pada komentar #%d di post [P%03d]\n", idx, cID);
    
    clear_list(&temp);
}

void handle_downvote_comment() {
    if (!loggedIn) {
        printf("Anda belum login! Silahkan login terlebih dahulu.\n");
        return;
    }

    ADVWORD(' ');
    if (EndWord) {
        puts("Error: command DOWNVOTE_COMMENT menerima 2 parameter!");
        puts("DOWNVOTE_COMMENT [POSTID] [COMMENTIDX]");
        return;
    }

    Word postID = currentWord;
    if( postID.Length != 4 && postID.TabWord[0] != 'P' ){
        puts("Error: Post ID tidak valid");
        return;
    }
    int cID = getIDVal(postID);

    ADVWORD(' ');
    if (EndWord) {
        puts("Error: command DOWNVOTE_COMMENT menerima 2 parameter!");
        puts("DOWNVOTE_COMMENT [POSTID] [COMMENTIDX]");
        return;
    }
    
    Word commentID = currentWord;
    if( IsAllDigit(commentID) == 0 ) {
        puts("Error: Comment ID harus bertipe integer");
        return;
    }
    unsigned char valid;
    int idx = WordToInt(commentID, &valid);
    
    ADVWORD(' ');
    if (!EndWord) {
        puts("Error: command DOWNVOTE_COMMENT hanya menerima 2 parameter!");
        puts("DOWNVOTE_COMMENT [POSTID] [COMMENTIDX]");
        return;
    }

    // Check if post exists
    List it = listPost;
    int postFound = 0;
    while(it != NULL){
        if( POST(it)->post_id == cID ) {
            postFound = 1;
            break;
        }
        it = it->next;
    }

    if( !postFound ) { 
        printf("Postingan dengan id P%03d tidak ditemukan!\n", cID);
        return;
    }

    // Retrieve all comments (Filter ke temp list)
    List temp = NULL;
    it = listComment;
    while( it != NULL ){
        if( COMMENT(it)->post_id == cID ){
            Comment* newComment = malloc(sizeof(Comment));
            *newComment = *COMMENT(it);
            push_back(&temp, newComment);
        }
        it = it->next;
    }

    // Validasi Index
    if( idx > length(temp) || idx <= 0 ) {
        printf("Post P%03d hanya memiliki %d comments!\n", cID, length(temp));
        clear_list(&temp);
        return;
    }

    // Cari Node di list temp sesuai index
    it = temp;
    int cnt = 1;
    while(cnt < idx && it != NULL){
        it = it->next;
        cnt++;
    }
    int comID = COMMENT(it)->comment_id;
    int authID = (COMMENT(it)->author_id);
    int* pAuthID = NULL;

    // Cari pointer asli di listComment global
    List commentNode = listComment;
    while (commentNode != NULL) {
        if (COMMENT(commentNode)->comment_id == comID) break;
        commentNode = commentNode->next;
    }

    // Comment tidak ditemukan (Safety check)
    if (commentNode == NULL) {
        printf("Comment dengan ID %d tidak ditemukan!\n", comID);
        clear_list(&temp);
        return;
    }

    // Cek kepemilikan
    if (COMMENT(commentNode)->author_id == curUser->uID) {
        puts("Anda tidak dapat memberikan vote pada komentar Anda sendiri!");
        clear_list(&temp);
        return;
    }

    User* pUser = NULL;
    it = listUser;
    while( it != NULL ){
        if( USER(it)->user_id == authID ){
            pUser = USER(it);
            break;
        }
        it = it->next;
    }

    // Cek status voting user sebelumnya
    List v = listVoting;
    while (v != NULL) {
        if (VOTING(v)->target_id   == comID &&
            VOTING(v)->user_id     == curUser->uID &&
            VOTING(v)->target_type == COMMENT) {

            if (VOTING(v)->vote_type == DOWNVOTE) {
                printf("Anda sudah memberikan downvote pada komentar #%d di post [P%03d]\n",
                       idx,
                       cID);
                
            } else {
                // Ubah UPVOTE jadi DOWNVOTE
                COMMENT(commentNode)->downvotes += 1;
                COMMENT(commentNode)->upvotes   -= 1;
                VOTING(v)->vote_type             = DOWNVOTE;
                printf("Vote Anda pada komentar #%d di post [P%03d] berhasil diubah menjadi downvote.\n",
                        idx,
                        cID);
                if( pUser != NULL) pUser->karma = pUser->karma - 2;
            }
            clear_list(&temp);
            return;
        }
        v = v->next;
    }

    // Jika belum pernah vote
    Voting *newData = malloc(sizeof(Voting));
    if (newData == NULL) {
        puts("Error: gagal mengalokasikan memori untuk voting.");
        clear_list(&temp);
        return;
    }
    *newData = createVoting(curUser->uID, COMMENT, comID, DOWNVOTE);
    push_back(&listVoting, newData);
    
    COMMENT(commentNode)->downvotes += 1;
    if( pUser != NULL ) pUser->karma = pUser->karma - 1;
    printf("Anda berhasil memberikan downvote pada komentar #%d di post [P%03d]\n", idx, cID);
    
    clear_list(&temp);
}


// security

void handle_enable_hashing() {
    ADVWORD(' ');
    if (!EndWord) {
        puts("Error: command ENABLE_HASHING tidak menerima parameter!");
        puts("ENABLE_HASHING");
        while (!EndWord) ADVWORD(' ');
        return;
    }

    if (hashingEnabled) {
        printf("Fitur password hashing sudah aktif dan tidak dapat dinonaktifkan.\n");
        return;
    }

    hashingEnabled = true;
    printf("Fitur password hashing berhasil diaktifkan.\n");

    Address curr = listUser;
    int count = 0;

    while (curr != NULL) {
        User *u = USER(curr);

        char hashed[64];

        hashPasswordToString(u->password.buffer, hashed, sizeof(hashed));

        copy(&u->password, hashed);

        count++;
        curr = curr->next;
    }

    printf("Konversi selesai! %d password telah di-hash.\n", count);
}


void handle_enable_encryption() {

    ADVWORD(' ');
    if (!EndWord) {
        puts("Error: command ENABLE_ENCRYPTION tidak menerima parameter!");
        puts("ENABLE_ENCRYPTION");
        while (!EndWord) {
            ADVWORD(' ');
        }
        return;
    }

    if (encryptEnabled) {
        printf("Fitur enkripsi file sudah aktif.\n");
    } 
    else {
        encryptEnabled = true;
        printf("Fitur enkripsi file berhasil diaktifkan.\n");
        printf("Penyimpanan berikutnya akan mengenkripsi berkas konfigurasi Groddit.\n");
    }
}

void handle_disable_encryption() {

    ADVWORD(' ');
    if (!EndWord) {
        puts("Error: command DISABLE_ENCRYPTION tidak menerima parameter!");
        puts("DISABLE_ENCRYPTION");
        while (!EndWord) {
            ADVWORD(' ');
        }
        return;
    }

    if (!encryptEnabled) {
        printf("Fitur enkripsi file sudah dalam keadaan nonaktif.\n");
    } 
    else {
        encryptEnabled = false;
        printf("Fitur enkripsi file berhasil dinonaktifkan.\n");
        printf("Penyimpanan berikutnya akan menyimpan berkas dalam bentuk plaintext.\n");
    }
}

void handle_undo_vote_post(){
    if( !loggedIn ){
        printf("Anda belum login! Silahkan login terlebih dahulu.\n");
        return;
    }

    ADVWORD(' ');
    if( EndWord ){
        puts("Error: command UNDO_POST hanya menerima 1 parameter!");
        puts("UNDO_POST [POST_ID]");
        return;
    }

    Word postID = currentWord;
    int pID = getIDVal(postID);

    ADVWORD(' ');
    if( !EndWord ){
        puts("Error: command UNDO_POST hanya menerima 1 parameter!");
        puts("UNDO_POST [POST_ID]");
        return;
    }

    // Cari Post
    List tempPost = listPost;
    while( tempPost != NULL ){
        if( POST(tempPost)->post_id == pID) break;
        tempPost = tempPost->next;
    }

    if( tempPost == NULL ){
        printf("Post dengan ID %s tidak ditemukan!\n", postID.TabWord);
        return;
    }

    User* pAuthor = NULL;
    List lUser = listUser;
    while (lUser != NULL) {
        if (USER(lUser)->user_id == POST(tempPost)->author_id) {
            pAuthor = USER(lUser);
            break;
        }
        lUser = lUser->next;
    }

    // Cari Voting di listVoting dan Hapus
    List prev = NULL;
    List curr = listVoting;
    boolean found = false;

    while( curr != NULL ){
        // Cek kecocokan
        if( VOTING(curr)->user_id == curUser->uID && VOTING(curr)->target_id == pID && VOTING(curr)->target_type == POST ) {
            
            found = true;
            
            // Kembalikan counter pada Post
            if( VOTING(curr)->vote_type == UPVOTE ){
                POST(tempPost)->upvotes -= 1;
                if (pAuthor != NULL) pAuthor->karma -= 1;
            } else {
                POST(tempPost)->downvotes -= 1;
                if (pAuthor != NULL) pAuthor->karma += 1;
            }

            // Hapus entry
            if( prev == NULL ){
                listVoting = curr->next;
            } else {
                prev->next = curr->next;
            }

            // Dealokasi memori
            free(curr->info);
            free(curr);
            
            printf("Vote pada post [P%03d] berhasil dibatalkan.\n", pID);
            break; 
        }

        prev = curr;
        curr = curr->next;
    }

    if( !found ){
        printf("Anda belum memberikan vote pada post [P%03d].\n", pID);
    }
}

void handle_undo_vote_comment() {
    if (!loggedIn) {
        printf("Anda belum login! Silahkan login terlebih dahulu.\n");
        return;
    }

    ADVWORD(' ');
    if (EndWord) {
        puts("Error: command UNDO_COMMENT menerima 2 parameter!");
        puts("UNDO_COMMENT [POSTID] [COMMENTIDX]");
        return;
    }

    Word postID = currentWord;
    if( postID.Length != 4 && postID.TabWord[0] != 'P' ){
        puts("Error: Post ID tidak valid");
        return;
    }
    int cID = getIDVal(postID);

    ADVWORD(' ');
    if (EndWord) {
        puts("Error: command UNDO_COMMENT menerima 2 parameter!");
        puts("UNDO_COMMENT [POSTID] [COMMENTIDX]");
        return;
    }
    
    Word commentID = currentWord;
    if( IsAllDigit(commentID) == 0 ) {
        puts("Error: Comment ID harus bertipe integer");
        return;
    }
    unsigned char valid;
    int idx = WordToInt(commentID, &valid);
    
    ADVWORD(' ');
    if (!EndWord) {
        puts("Error: command UNDO_COMMENT hanya menerima 2 parameter!");
        puts("UNDO_COMMENT [POSTID] [COMMENTIDX]");
        return;
    }

    List it = listPost;
    int postFound = 0;
    while(it != NULL){
        if( POST(it)->post_id == cID ) {
            postFound = 1;
            break;
        }
        it = it->next;
    }

    if( !postFound ) { 
        printf("Postingan dengan id P%03d tidak ditemukan!\n", cID);
        return;
    }

    List temp = NULL;
    it = listComment;
    while( it != NULL ){
        if( COMMENT(it)->post_id == cID ){
            Comment* newComment = malloc(sizeof(Comment));
            *newComment = *COMMENT(it);
            push_back(&temp, newComment);
        }
        it = it->next;
    }

    if( idx > length(temp) || idx <= 0 ) {
        printf("Post P%03d hanya memiliki %d comments!\n", cID, length(temp));
        clear_list(&temp);
        return;
    }

    List t = temp;
    int cnt = 1;
    while(cnt < idx && t != NULL){
        t = t->next;
        cnt++;
    }
    int comID = COMMENT(t)->comment_id;
    int authID = COMMENT(t)->author_id;

    List commentNode = listComment;
    while (commentNode != NULL) {
        if (COMMENT(commentNode)->comment_id == comID) break;
        commentNode = commentNode->next;
    }

    if (commentNode == NULL) {
        printf("Comment dengan ID %d tidak ditemukan!\n", comID);
        clear_list(&temp);
        return;
    }

    User* pUser = NULL;
    it = listUser;
    while( it != NULL ){
        if( USER(it)->user_id == authID ){
            pUser = USER(it);
            break;
        }
        it = it->next;
    }

    List prev = NULL;
    List curr = listVoting;
    int found = 0;

    while( curr != NULL ){
        if( VOTING(curr)->user_id == curUser->uID && 
            VOTING(curr)->target_id == comID && 
            VOTING(curr)->target_type == COMMENT ) {
            
            found = 1;
            
            if( VOTING(curr)->vote_type == UPVOTE ){
                COMMENT(commentNode)->upvotes -= 1;
                if(pUser != NULL) pUser->karma -= 1;
            } else { 
                COMMENT(commentNode)->downvotes -= 1;
                if(pUser != NULL) pUser->karma += 1;
            }

            if( prev == NULL ){
                listVoting = curr->next;
            } else {
                prev->next = curr->next;
            }

            free(curr->info);
            free(curr);
            
            printf("Vote Anda pada komentar #%d di post [P%03d] berhasil dibatalkan.\n", idx, cID);
            break;
        }

        prev = curr;
        curr = curr->next;
    }

    if( !found ){
        printf("Anda belum memberikan vote pada komentar #%d di post [P%03d].\n", idx, cID);
    }

    clear_list(&temp);
}

// ======================= SOCIAL ==============================
void handle_follow(){
    if( !loggedIn ){
        printf("Anda belum login! Silahkan login terlebih dahulu.\n");
        return;
    }

    ADVWORD(' ');
    Word w = currentWord;
    if( EndWord ){
        puts("Error: command FOLLOW menerima 1 parameter!");
        puts("FOLLOW [USERNAME]");
        return;
    }

    ADVWORD(' ');
    if( !EndWord ){
        puts("Error: command FOLLOW hanya menerima 1 parameter!");
        puts("FOLLOW [USERNAME]");
        return;
    }

    List temp = listUser;
    User* user = NULL;
    while( temp != NULL ){
        if( string_strcmp(USER(temp)->username.buffer,w.TabWord) == 0 ){
            // WARN : changed user = temp to user = USER(temp)
            user = USER(temp);
            break;
        }
        temp = temp->next;
    }

    if( user == NULL ){
        printf("Tidak ada user dengan username : %s\n", w.TabWord);
        return;
    }

    follow(curUser, user);
}

void handle_unfollow(){
    if( !loggedIn ){
        printf("Anda belum login! Silahkan login terlebih dahulu.\n");
        return;
    }

    ADVWORD(' ');
    Word w = currentWord;
    if( EndWord ){
        puts("Error: command UNFOLLOW menerima 1 parameter!");
        puts("UNFOLLOW [USERNAME]");
        return;
    }

    ADVWORD(' ');
    if( !EndWord ){
        puts("Error: command UNFOLLOW hanya menerima 1 parameter!");
        puts("UNFOLLOW [USERNAME]");
        return;
    }

    List temp = listUser;
    User* user = NULL;
    while( temp != NULL ){
        if( string_strcmp(USER(temp)->username.buffer,w.TabWord) == 0 ){
            // WARN : changed user = temp to user = USER(temp)
            user = USER(temp);
            break;
        }
        temp = temp->next;
    }

    if( user == NULL ){
        printf("Tidak ada user dengan username : %s\n", w.TabWord);
        return;
    }

    unfollow(curUser, user);
}

void handle_follower(){
    ADVWORD(' ');
    Word w = currentWord;
    if( EndWord ){
        puts("Error: command FOLLOWERS menerima 1 parameter!");
        puts("FOLLOWERS [USERNAME]");
        return;
    }

    ADVWORD(' ');
    if( !EndWord ){
        puts("Error: command FOLLOWERS hanya menerima 1 parameter!");
        puts("FOLLOWERS [USERNAME]");
        return;
    }

    List temp = listUser;
    User* user = NULL;
    while( temp != NULL ){
        if( string_strcmp(USER(temp)->username.buffer,w.TabWord) == 0 ){
            // WARN : changed user = temp to user = USER(temp)
            user = USER(temp);
            break;
        }
        temp = temp->next;
    }

    if( user == NULL ){
        printf("Tidak ada user dengan username : %s\n", w.TabWord);
        return;
    }

    display_followers(user);
}

void handle_following(){
    ADVWORD(' ');
    Word w = currentWord;
    if( EndWord ){
        puts("Error: command FOLLOWING menerima 1 parameter!");
        puts("FOLLOWING [USERNAME]");
        return;
    }

    ADVWORD(' ');
    if( !EndWord ){
        puts("Error: command FOLLOWING hanya menerima 1 parameter!");
        puts("FOLLOWING [USERNAME]");
        return;
    }

    List temp = listUser;
    User* user = NULL;
    while( temp != NULL ){
        if( string_strcmp(USER(temp)->username.buffer,w.TabWord) == 0 ){
            // WARN : changed user = temp to user = USER(temp)
            user = USER(temp);
            break;
        }
        temp = temp->next;
    }

    if( user == NULL ){
        printf("Tidak ada user dengan username : %s\n", w.TabWord);
        return;
    }

    display_following(user);
}

void handle_friend_recommendation(){
    if( !loggedIn ){
        printf("Anda belum login! Silahkan login terlebih dahulu.\n");
        return;
    }
    recommendation(curUser);
}

void handle_search_user(){
    ADVWORD(' ');
    Word w = currentWord;
    if( EndWord ){
        puts("Error: command SEARCH_USER menerima 1 parameter!");
        puts("SEARCH_USER [USERNAME]");
        return;
    }

    ADVWORD(' ');
    if( !EndWord ){
        puts("Error: command SEARCH_USER hanya menerima 1 parameter!");
        puts("SEARCH_USER [USERNAME]");
        return;
    }

    printf("Menampilkan hasil pencarian user dengan prefix '%s'...\n", w.TabWord);
    trie_advanced_search(&trie[0], w.TabWord, NAME);
}

void handle_search_subgroddit(){
    ADVWORD(' ');
    Word w = currentWord;
    if( EndWord ){
        puts("Error: command SEARCH_SUBGRODDIT menerima 1 parameter!");
        puts("SEARCH_SUBGRODDIT [SUB]");
        return;
    }

    ADVWORD(' ');
    if( !EndWord ){
        puts("Error: command SEARCH_SUBGRODDIT hanya menerima 1 parameter!");
        puts("SEARCH_SUBGRODDIT [SUB]");
        return;
    }

    printf("Menampilkan hasil pencarian subgroddit dengan prefix '%s'...\n", w.TabWord);
    trie_advanced_search(&trie[1], w.TabWord, SUB);
}

void handle_search_post(){
    ADVWORD(' ');
    Word w = currentWord;
    if( EndWord ){
        puts("Error: command SEARCH_POST menerima 1 parameter!");
        puts("SEARCH_POST [POST]");
        return;
    }

    ADVWORD(' ');
    if( !EndWord ){
        puts("Error: command SEARCH_POST hanya menerima 1 parameter!");
        puts("SEARCH_POST [POST]");
        return;
    }

    printf("Menampilkan hasil pencarian post dengan prefix '%s'...\n", w.TabWord);
    trie_advanced_search(&trie[2], w.TabWord, POSTS);
}


// ======================= FEED ==============================
// WARN : made into char*
int cmp_asc(const Data_string *a, const Data_string *b) {
    return string_strcmp((char*)a->buffer, (char*)b->buffer);
}

int cmp_des(const Data_string *a, const Data_string *b){
    return -1*cmp_asc(a,b);
}

void handle_show_feed(){
    if( !loggedIn ){
        printf("Anda belum login! Silahkan login terlebih dahulu.\n");
        return;
    }

    ADVWORD(' ');
    Word w = currentWord;
    if( EndWord ){
        puts("Error: command SHOW_FEED menerima 2 parameter!");
        puts("SHOW_FEED [LATEST/NEWEST] [LIMIT]");
        return;
    }

    Heap *h = NULL;
    Comparator cmp;

    if( string_strcmp(w.TabWord,"LATEST") == 0 ){
        h = heapPostDes; 
        cmp = (Comparator) cmp_post_new_incr; 
    }
    else if( string_strcmp(w.TabWord,"NEWEST") == 0 ){
        h = heapPostAsc;
        cmp = (Comparator) cmp_post_new_decr;
    }
    else{
        puts("Error: Parameter kedua harus bernilai LATEST / NEWEST");
        return;
    }

    ADVWORD(' ');
    w = currentWord;
    if( !IsAllDigit(w) ){
        puts("Error: [LIMIT] harus bertipe INTEGER");
        return;
    }
    
    boolean validInt;
    int limit = WordToInt(w, &validInt);
    if( !validInt ){
        puts("Eror: limit tidak valid");
        return;
    }
    
    if (limit <= 0) return;

    ADVWORD(' ');
    if( !EndWord ){
        puts("Eror: command SHOW_FEED hanya menerima 2 parameter!");
        puts("SHOW_FEED [LATEST/NEWEST] [LIMIT]");
        return;
    }

    int currentHeapSize = h->count;
    if (currentHeapSize == 0) {
        printf("Feed kosong. Kamu belum mengikuti siapa pun.\n");
        return;
    }

    Post **tempArr = (Post**) malloc(currentHeapSize * sizeof(Post*));
    int tempCount = 0;
    int printCount = 0;

    puts("═════════════════════════════════════════");
    if( h == heapPostDes ) printf("Feed %s (sorted by LATEST - newest first)\n", curUser->username.buffer);
    else printf("Feed %s (sorted by NEWEST - latest first)\n", curUser->username.buffer);
    puts("═════════════════════════════════════════");

    // Loop Pop
    while(h->count > 0 && printCount < limit){
        Post* p = top(h);
        pop(h, cmp);
        tempArr[tempCount++] = p;
        if( curUser->following[p->author_id] != NULL ) {
            printCount++;
            char* authorName = get_username_by_id(p->author_id);
            printf("%d. [P%03d] %s (%s) - oleh %s\n",
                printCount,
                p->post_id, 
                p->title.buffer, 
                p->created_at.buffer, 
                authorName);
        }
    }

    if (printCount == 0) {
        printf("Feed kosong. Tidak ada postingan dari teman yang kamu ikuti.\n");
    }

    for(int i = 0 ; i < tempCount ; i++){
        push(h, tempArr[i], cmp);
    }

    free(tempArr);
}

// =========================== TRENDING ================================
// ---------------------------  Helper  --------------------------------

typedef struct {
    char word[100]; 
    int count;  
} PairCnt;

void process_text(char* text,List* l) {
    if (text == NULL) return;

    char buffer[100];
    int buf_idx = 0;
    int i = 0;

    // Loop sampai akhir string
    while (text[i] != '\0') {
        char c = text[i];

        // Jika alphanumeric, masukkan ke buffer
        if (string_isalnum(c)) {
            if (buf_idx < 99) { 
                buffer[buf_idx++] = string_toLower(c); // Lowercase
            }
        } 
        // Jika pemisah (spasi, tanda baca, dll)
        else {
            if (buf_idx > 0) {
                buffer[buf_idx] = '\0';

                List tl = *l;
                while(tl != NULL){
                    if (string_strcmp(((PairCnt*)(tl->info))->word, buffer) == 0) {
                        ((PairCnt*)(tl->info))->count = ((PairCnt*)(tl->info))->count + 1; // Holy disgusting code 
                        break;
                    }
                    tl = tl->next;
                }

                // Masukkan ke list
                if( tl == NULL ){
                    PairCnt* newWord = malloc(sizeof(PairCnt));
                    string_copyStringToString(newWord->word, buf_idx, buffer);
                    newWord->count = 1;
                    push_back(l, newWord);
                    buf_idx = 0;
                }
            }
        }
        i++;
    }

    // Cek sisa buffer jika string berakhir tanpa tanda baca
    if (buf_idx > 0) {
        buffer[buf_idx] = '\0';

        List tl = *l;
        while(tl != NULL){
            if (string_strcmp(((PairCnt*)(tl->info))->word, buffer) == 0) {
                ((PairCnt*)(tl->info))->count = ((PairCnt*)(tl->info))->count + 1; // Holy disgusting code 
                break;
            }
            tl = tl->next;
        }

        // Masukkan ke list
        if( tl == NULL ){
            PairCnt* newWord = malloc(sizeof(PairCnt));
            string_copyStringToString(newWord->word, buf_idx, buffer);
            newWord->count = 1;
            push_back(l, newWord);
            buf_idx = 0;
        }
    }
}  

int compare_descending(void* a, void* b) {
    PairCnt* p1 = (PairCnt*)a;
    PairCnt* p2 = (PairCnt*)b;
    return p2->count - p1->count;
}

//=======================================================================
void handle_trending() {
    Word subgroddit_name;
    int duration_val;
    Word unit;

    ADVWORD(' ');
    if (EndWord) {
        puts("Error: command TRENDING memerlukan tiga parameter");
        puts("TRENDING <subgroddit> <waktu> <hour/minute/second>");
        return;
    }
    subgroddit_name = currentWord;

    ADVWORD(' ');
    if (EndWord) {
        puts("Error: command TRENDING memerlukan tiga parameter");
        puts("TRENDING <subgroddit> <waktu> <hour/minute/second>");
        return;
    }
    if( IsAllDigit(currentWord) == 0 ) {
        puts("Error: command TRENDING memerlukan tiga parameter");
        puts("TRENDING <subgroddit> <waktu> <hour/minute/second>");
        return;
    }
    boolean tumbal;
    duration_val = WordToInt(currentWord, &tumbal);

    ADVWORD(' ');
    unit = currentWord;

    ADVWORD(' ');
    if (!EndWord) {
        puts("Error: command TRENDING hanya memerlukan tiga parameter");
        puts("TRENDING <subgroddit> <waktu> <hour/minute/second>");
        return;
    }

    // ---  Validasi Subgroddit ---
    int target_sub_id = -1;
    Address p = listSubgroddit;
    while (p != NULL) {
        if (string_strcmp(SUBGRODDI(p)->name.buffer, subgroddit_name.TabWord) == 0) {
            target_sub_id = SUBGRODDI(p)->subgroddit_id;
            break;
        }
        p = p->next;
    }

    if (target_sub_id == -1) {
        printf("Subgroddit %s belum ditemukan!\n", subgroddit_name.TabWord);
        puts("Gunakan perintah CREATE_SUBGRODDIT untuk membuatnya terlebih dahulu.");
        return;
    }

    // Cutoff
    time_t current_time = time(NULL);
    double seconds_offset = 0;

    // Cek substring
    int is_hour = 0, is_minute = 0, is_second = 0;
    if ( string_strcmp(unit.TabWord, "hour") == 0 ) seconds_offset = duration_val * 3600;
    else if ( string_strcmp(unit.TabWord, "minute") == 0) seconds_offset = duration_val * 60;
    else if( string_strcmp(unit.TabWord, "second") == 0 ) seconds_offset = duration_val;
    else{
        puts("Error: duration tidak valid");
        puts("duration bernilai hours / minute / second");
    }

    time_t cutoff_time = current_time - (time_t)seconds_offset;

    // ---  Proses Post ---
    List listWord = NULL;
    Address pPost = listPost;
    while (pPost != NULL) {
        Post* post = POST(pPost);
        time_t post_time = parse_date(post->created_at.buffer);

        // Filter: ID cocok dan Waktu masih dalam range
        if (post->subgroddit_id == target_sub_id && difftime(post_time, cutoff_time) >= 0) {
            process_text(post->title.buffer,&listWord);
            process_text(post->content.buffer,&listWord);
        }
        pPost = pPost->next;
    }

    // --- 5. Sorting & Output ---
    list_sort(&listWord, compare_descending);

    printf("╔════════════════════════════════════════════════════╗\n");
    printf("║                    TRENDING IN %-32s               ║\n", subgroddit_name.TabWord);
    printf("╚════════════════════════════════════════════════════╝\n\n");

    int len = length(listWord);
    if ( len == 0) {
        printf("\nTidak ada aktivitas trending.\n");
        return;
    }

    int limit = (len < 5) ? len : 5;
    List tList = listWord;
    int i = 0;
    while(limit > 0 && tList != NULL){
        printf("%d. \"%-15s\" - %d mentions\n", i + 1, ((PairCnt*)(tList->info))->word, ((PairCnt*)(tList->info))->count);
        tList = tList->next;
        limit--;
        i++;
    }
    printf("\n");

    // ---  Hottest Topic  ---
    char* top_keyword = ((PairCnt*)(listWord->info))->word;
    char* hottest_title = "Unknown";

    pPost = listPost;
    while (pPost != NULL) {
        Post* post = POST(pPost);
        time_t post_time = parse_date(post->created_at.buffer);

        if (post->subgroddit_id == target_sub_id && difftime(post_time, cutoff_time) >= 0) {
            int found = 0;
            char temp_buf[100];
            int idx = 0;

            // Scan title
            int j = 0;
            while(post->title.buffer[j] != '\0') {
                char c = post->title.buffer[j];
                if(string_isalnum(c)) {
                    temp_buf[idx++] = string_toLower(c);
                } else {
                    if(idx > 0) {
                        temp_buf[idx] = '\0';
                        if(string_strcmp(temp_buf, top_keyword) == 0) { found = 1; break; }
                        idx = 0;
                    }
                }
                j++;
            }
            if(idx > 0 && !found) {
                 temp_buf[idx] = '\0';
                 if(string_strcmp(temp_buf, top_keyword) == 0) found = 1;
            }

            // If not found, scan content
            if (!found) {
                idx = 0; j = 0;
                while(post->content.buffer[j] != '\0') {
                    char c = post->content.buffer[j];
                    if(string_isalnum(c)) {
                        temp_buf[idx++] = string_toLower(c);
                    } else {
                        if(idx > 0) {
                            temp_buf[idx] = '\0';
                            if(string_strcmp(temp_buf, top_keyword) == 0) { found = 1; break; }
                            idx = 0;
                        }
                    }
                    j++;
                }
                if(idx > 0 && !found) {
                     temp_buf[idx] = '\0';
                     if(string_strcmp(temp_buf, top_keyword) == 0) found = 1;
                }
            }

            // Found a related post
            if (found) {
                hottest_title = post->title.buffer;
                break;
            }
        }
        pPost = pPost->next;
    }

    printf("Hottest topic: \"%s\" in \"%s\"\n", top_keyword, hottest_title);
    while (listWord != NULL) {
        Address temp = listWord;
        listWord = listWord->next;
        free(temp->info); // Hapus struct PairCnt
        free(temp);       // Hapus Node
    }
}

// ======================================= EXTRAS =======================================

void handle_help() {

    ADVWORD(' ');
    if (!EndWord) {
        puts("Error: command HELP tidak menerima parameter!");
        return;
    }

    color(blue);
    bold();
    italic();
    printf("====================================================\n");
    printf("||                     HELP                       ||\n");
    printf("====================================================\n");
    bold_off();
    italic_off();
    color(reset);

    if (!loggedIn) {
        printf("Anda belum login.\n");
        printf("Perintah yang tersedia sebelum login:\n\n");

        printf("== Autentikasi & Konfigurasi ==\n");
        printf("  REGISTER                                    : Mendaftarkan akun baru.\n");
        printf("  LOGIN                                       : Masuk ke akun yang sudah terdaftar.\n");
        printf("  LOAD                                        : Memuat data dari folder konfigurasi.\n");
        printf("  ENABLE_HASHING                              : Mengaktifkan hashing pada password.\n");
        printf("  ENABLE_ENCRYPTION                           : Mengaktifkan enkripsi file konfigurasi.\n");
        printf("  DISABLE_ENCRYPTION                          : Menonaktifkan enkripsi file konfigurasi.\n");
        printf("  HELP                                        : Menampilkan daftar perintah.\n");
        printf("  QUIT                                        : Keluar dari aplikasi Groddit.\n");

    } else {
        printf("Anda sudah login sebagai %s.\n", curUser->username.buffer);
        printf("Perintah yang tersedia:\n\n");

        printf("== Akun & Keamanan ==\n");
        printf("  PROFILE [USERNAME]                          : Menampilkan profil pengguna.\n");
        printf("  LOGOUT                                      : Keluar dari akun saat ini.\n");
        printf("  SAVE                                        : Menyimpan seluruh state Groddit.\n");
        printf("  ENABLE_HASHING                              : Mengaktifkan hashing pada password.\n");
        printf("  ENABLE_ENCRYPTION                           : Mengaktifkan enkripsi file konfigurasi.\n");
        printf("  DISABLE_ENCRYPTION                          : Menonaktifkan enkripsi file konfigurasi.\n");
        printf("  QUIT                                        : Keluar dari aplikasi Groddit.\n\n");

        printf("== Subgroddit & Post ==\n");
        printf("  CREATE_SUBGRODDIT [NAME]                    : Membuat subgroddit baru (NAME diawali \"r/\").\n");
        printf("  VIEW_SUBGRODDIT [NAME] [MODE] [ORDER]       : Melihat daftar post di suatu subgroddit.\n");
        printf("  POST                                        : Membuat post baru.\n");
        printf("  VIEW_POST [POST_ID]                         : Melihat detail sebuah post dan komentar.\n");
        printf("  DELETE_POST [POST_ID]                       : Menghapus post milik sendiri.\n\n");

        printf("== Komentar ==\n");
        printf("  COMMENT [POST_ID] [-1/COMMENT_ID]           : Menambahkan komentar atau reply.\n");
        printf("  DELETE_COMMENT [POST_ID] [COMMENT_ID]       : Menghapus komentar milik sendiri.\n\n");

        printf("== Voting & Karma ==\n");
        printf("  UPVOTE_POST [POST_ID]                       : Memberi upvote pada post.\n");
        printf("  DOWNVOTE_POST [POST_ID]                     : Memberi downvote pada post.\n");
        printf("  UNDO_VOTE_POST [POST_ID]                    : Membatalkan vote pada post.\n");
        printf("  UPVOTE_COMMENT [POST_ID] [COMMENT_ID]       : Memberi upvote pada komentar.\n");
        printf("  DOWNVOTE_COMMENT [POST_ID] [COMMENT_ID]     : Memberi downvote pada komentar.\n");
        printf("  UNDO_VOTE_COMMENT [POST_ID] [COMMENT_ID]    : Membatalkan vote pada komentar.\n\n");

        printf("== Sosial ==\n");
        printf("  FOLLOW [USERNAME]                           : Mengikuti pengguna lain.\n");
        printf("  UNFOLLOW [USERNAME]                         : Berhenti mengikuti pengguna lain.\n");
        printf("  FOLLOWERS [USERNAME]                        : Menampilkan daftar follower.\n");
        printf("  FOLLOWING [USERNAME]                        : Menampilkan daftar akun yang di-follow.\n");
        printf("  FRIEND_RECOMMENDATION                       : Menampilkan rekomendasi teman.\n\n");

        printf("== Pencarian & Feed ==\n");
        printf("  SEARCH_USER [PREFIX]                        : Mencari user berdasarkan prefix username.\n");
        printf("  SEARCH_POST [PREFIX]                        : Mencari post berdasarkan prefix judul.\n");
        printf("  SEARCH_SUBGRODDIT [PREFIX]                  : Mencari subgroddit berdasarkan prefix nama.\n");
        printf("  SHOW_FEED [LATEST/NEWEST] [LIMIT]           : Menampilkan feed dari akun yang di-follow.\n");
        printf("  TRENDING [SUBGRODDIT_NAME] [DURASI] [UNIT]  : Menampilkan kata-kata trending di subgroddit.\n\n");

        printf("== Lainnya ==\n");
        printf("  HELP                                        : Menampilkan daftar perintah ini.\n");
    }
}
