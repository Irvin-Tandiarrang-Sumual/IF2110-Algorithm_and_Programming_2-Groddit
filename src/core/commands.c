#include "../adt/commands.h"
#include "../adt/graph.h"
#include "../adt/mesinkata.h"
#include "../adt/adt-string.h"
#include "../adt/adt-sederhana.h"
#include "../utils/algorithms.h"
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
        puts("Eror: command REGISTER hanya menerima 1 parameter!");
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
        currentWord.TabWord,       // password (char*) → Data_string di createUser
        0,                         // karma awal
        created_at                 // char* created_at (User.created_at)
    );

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

    // Terima input username
    puts("Masukkan username:");    
    STARTWORD(' ');
    ADVWORD(' ');

    if (!EndWord) {
        printf("Error: Username tidak boleh ada spasi.\n");
        while (!EndWord) ADVWORD(' ');
        return;
    }

    // Cari user dalam list
    List t = listUser;
    while (t != NULL && string_strcmp(USER(t)->username.buffer, currentWord.TabWord) != 0) {
        t = t->next;
    }
    
    if (t == NULL) {
        puts("Eror: username tidak ditemukan!\n");
        return;
    }

    // Match password
    puts("Masukkan kata sandi:");
    STARTWORD('\n');

    if (string_strcmp(USER(t)->password.buffer, currentWord.TabWord) == 0) {
        puts("\nLogin berhasil, selamat datang di Groddit!\n");
        loggedIn = true;
        curUser  = USER(t);
    } else {
        puts("\nPassword yang diinput salah!\n");
    }
}

void handle_logout() {
    // Handle kasus belum login
    if (!loggedIn) {
        puts("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n");
        return;
    }

    // Logout
    curUser  = NULL;
    loggedIn = false;
}

void handle_quit() {
    puts("Anda telah keluar dari program Groddit.\n");
    exit(0);
}

void handle_profile() {
    // Get input name
    ADVWORD(' ');
    if (EndWord) {
        puts("Eror: command PROFILE memerlukan input username!");
        puts("PROFILE [USERNAME]");
        return;
    }
    Word name = currentWord;
    ADVWORD(' ');
    if (!EndWord) {
        puts("Eror : command PROFILE hanya menerima 1 parameter!");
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
 
    if (curUser != NULL && curUser->following[USER(l)->uID]) {
        puts("\nAnda mengikuti pengguna ini.\n");
    } else {
        puts("\nAnda tidak mengikuti pengguna ini.\n");
    }

    // TODO : Post terbaru

    puts("---------------------");
}

// =================================== VOTING ===================================
void handle_upvote_post() {
    if (!loggedIn) {
        printf("Anda belum login! Silahkan login terlebih dahulu.\n");
        return;
    }

    ADVWORD(' ');
    if (EndWord) {
        puts("Eror: command UPVOTE_POST hanya menerima 1 parameter!");
        puts("UPVOTE_POST [POST_ID]");
        return;
    }

    Word postID = currentWord;
    int  pID    = getIDVal(postID);

    ADVWORD(' ');
    if (!EndWord) {
        puts("Eror: command UPVOTE_POST hanya menerima 1 parameter!");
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
    printf("Berhasil memberikan upvote pada post [P%03d].\n", pID);
}

void handle_downvote_post() {
    if (!loggedIn) {
        printf("Anda belum login! Silahkan login terlebih dahulu.\n");
        return;
    }

    ADVWORD(' ');
    if (EndWord) {
        puts("Eror: command DOWNVOTE_POST hanya menerima 1 parameter!");
        puts("DOWNVOTE_POST [POST_ID]");
        return;
    }

    Word postID = currentWord;
    int  pID    = getIDVal(postID);

    ADVWORD(' ');
    if (!EndWord) {
        puts("Eror: command DOWNVOTE_POST hanya menerima 1 parameter!");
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
    printf("Berhasil memberikan downvote pada post [P%03d].\n", pID);
}

void handle_upvote_comment() {
    if (!loggedIn) {
        printf("Anda belum login! Silahkan login terlebih dahulu.\n");
        return;
    }

    ADVWORD(' ');
    if (EndWord) {
        puts("Eror: command UPVOTE_COMMENT menerima 2 parameter!");
        puts("UPVOTE_COMMENT [POSTID] [COMMENTIDX]");
        return;
    }

    Word postID = currentWord;
    if( postID.Length != 4 && postID.TabWord[0] != 'P' ){
        puts("Eror: Post ID tidak valid");
        return;
    }
    int cID = getIDVal(postID);

    ADVWORD(' ');
    if (EndWord) {
        puts("Eror: command UPVOTE_COMMENT menerima 2 parameter!");
        puts("UPVOTE_COMMENT [POSTID] [COMMENTIDX]");
        return;
    }
    
    Word commentID = currentWord;
    if( IsAllDigit(commentID) == 0 ) {
        puts("Eror: Comment ID harus bertipe integer");
        return;
    }
    unsigned char* valid;
    int idx = WordToInt(commentID, &valid);
    
    ADVWORD(' ');
    if (!EndWord) {
        puts("Eror: command UPVOTE_COMMENT hanya menerima 2 parameter!");
        puts("UPVOTE_COMMENT [POSTID] [COMMENTIDX]");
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

    // Cari pointer asli di listComment global
    List commentNode = listComment;
    while (commentNode != NULL) {
        if (COMMENT(commentNode)->comment_id == comID) break;
        commentNode = commentNode->next;
    }

    // Comment tidak ditemukan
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

    // Cek status voting user sebelumnya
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
                // Ubah DOWNVOTE jadi UPVOTE
                COMMENT(commentNode)->upvotes   += 1;
                COMMENT(commentNode)->downvotes -= 1;
                VOTING(v)->vote_type             = UPVOTE;
                printf("Vote Anda pada komentar #%d di post [P%03d] berhasil diubah menjadi upvote.\n",
                        idx,
                        cID);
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
    *newData = createVoting(curUser->uID, COMMENT, comID, UPVOTE);
    push_back(&listVoting, newData);
    
    COMMENT(commentNode)->upvotes += 1;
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
        puts("Eror: command DOWNVOTE_COMMENT menerima 2 parameter!");
        puts("DOWNVOTE_COMMENT [POSTID] [COMMENTIDX]");
        return;
    }

    Word postID = currentWord;
    if( postID.Length != 4 && postID.TabWord[0] != 'P' ){
        puts("Eror: Post ID tidak valid");
        return;
    }
    int cID = getIDVal(postID);

    ADVWORD(' ');
    if (EndWord) {
        puts("Eror: command DOWNVOTE_COMMENT menerima 2 parameter!");
        puts("DOWNVOTE_COMMENT [POSTID] [COMMENTIDX]");
        return;
    }
    
    Word commentID = currentWord;
    if( IsAllDigit(commentID) == 0 ) {
        puts("Eror: Comment ID harus bertipe integer");
        return;
    }
    unsigned char* valid;
    int idx = WordToInt(commentID, &valid);
    
    ADVWORD(' ');
    if (!EndWord) {
        puts("Eror: command DOWNVOTE_COMMENT hanya menerima 2 parameter!");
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
    printf("Anda berhasil memberikan downvote pada komentar #%d di post [P%03d]\n", idx, cID);
    
    clear_list(&temp);
}

void handle_undo_vote_post(){
    if( !loggedIn ){
        printf("Anda belum login! Silahkan login terlebih dahulu.\n");
        return;
    }

    ADVWORD(' ');
    if( EndWord ){
        puts("Eror: command UNDO_POST hanya menerima 1 parameter!");
        puts("UNDO_POST [POST_ID]");
        return;
    }

    Word postID = currentWord;
    int pID = getIDVal(postID);

    ADVWORD(' ');
    if( !EndWord ){
        puts("Eror: command UNDO_POST hanya menerima 1 parameter!");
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
            } else {
                POST(tempPost)->downvotes -= 1;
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
        puts("Eror: command UNDO_COMMENT menerima 2 parameter!");
        puts("UNDO_COMMENT [POSTID] [COMMENTIDX]");
        return;
    }

    Word postID = currentWord;
    if( postID.Length != 4 && postID.TabWord[0] != 'P' ){
        puts("Eror: Post ID tidak valid");
        return;
    }
    int cID = getIDVal(postID);

    ADVWORD(' ');
    if (EndWord) {
        puts("Eror: command UNDO_COMMENT menerima 2 parameter!");
        puts("UNDO_COMMENT [POSTID] [COMMENTIDX]");
        return;
    }
    
    Word commentID = currentWord;
    if( IsAllDigit(commentID) == 0 ) {
        puts("Eror: Comment ID harus bertipe integer");
        return;
    }
    unsigned char* valid;
    int idx = WordToInt(commentID, &valid);
    
    ADVWORD(' ');
    if (!EndWord) {
        puts("Eror: command UNDO_COMMENT hanya menerima 2 parameter!");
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
            } else { 
                COMMENT(commentNode)->downvotes -= 1;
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
// TODO : add to LOAD
void handle_follow(){
    if( !loggedIn ){
        printf("Anda belum login! Silahkan login terlebih dahulu.\n");
        return;
    }

    ADVWORD(' ');
    Word w = currentWord;
    if( EndWord ){
        puts("Eror: command FOLLOW menerima 1 parameter!");
        puts("FOLLOW [USERNAME]");
        return;
    }

    ADVWORD(' ');
    if( !EndWord ){
        puts("Eror: command FOLLOW hanya menerima 1 parameter!");
        puts("FOLLOW [USERNAME]");
        return;
    }

    List temp = listUser;
    User* user = NULL;
    while( temp != NULL ){
        if( dataString_strcmp(USER(temp)->username,w) == 0 ){
            user = temp;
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
        puts("Eror: command UNFOLLOW menerima 1 parameter!");
        puts("UNFOLLOW [USERNAME]");
        return;
    }

    ADVWORD(' ');
    if( !EndWord ){
        puts("Eror: command UNFOLLOW hanya menerima 1 parameter!");
        puts("UNFOLLOW [USERNAME]");
        return;
    }

    List temp = listUser;
    User* user = NULL;
    while( temp != NULL ){
        if( dataString_strcmp(USER(temp)->username,w) == 0 ){
            user = temp;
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
        puts("Eror: command FOLLOWERS menerima 1 parameter!");
        puts("FOLLOWERS [USERNAME]");
        return;
    }

    ADVWORD(' ');
    if( !EndWord ){
        puts("Eror: command FOLLOWERS hanya menerima 1 parameter!");
        puts("FOLLOWERS [USERNAME]");
        return;
    }

    List temp = listUser;
    User* user = NULL;
    while( temp != NULL ){
        if( dataString_strcmp(USER(temp)->username,w) == 0 ){
            user = temp;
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
        puts("Eror: command FOLLOWING menerima 1 parameter!");
        puts("FOLLOWING [USERNAME]");
        return;
    }

    ADVWORD(' ');
    if( !EndWord ){
        puts("Eror: command FOLLOWING hanya menerima 1 parameter!");
        puts("FOLLOWING [USERNAME]");
        return;
    }

    List temp = listUser;
    User* user = NULL;
    while( temp != NULL ){
        if( dataString_strcmp(USER(temp)->username,w) == 0 ){
            user = temp;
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

// ================================ ADVANCED SEARCH =====================================
// TODO : add trie push to LOAD REGISTER POST CREATE_SUBGRODDIT
void handle_search_user(){
    ADVWORD(' ');
    Word w = currentWord;
    if( EndWord ){
        puts("Eror: command SEARCH_USER menerima 1 parameter!");
        puts("SEARCH_USER [USERNAME]");
        return;
    }

    ADVWORD(' ');
    if( !EndWord ){
        puts("Eror: command SEARCH_USER hanya menerima 1 parameter!");
        puts("SEARCH_USER [USERNAME]");
        return;
    }

    printf("Menampilkan hasil pencarian user dengan prefix '%s'...", w.TabWord);
    trie_advanced_search(&trie[0], w.TabWord, NAME);
}

void handle_search_subgroddit(){
    ADVWORD(' ');
    Word w = currentWord;
    if( EndWord ){
        puts("Eror: command SEARCH_SUBGRODDIT menerima 1 parameter!");
        puts("SEARCH_SUBGRODDIT [SUB]");
        return;
    }

    ADVWORD(' ');
    if( !EndWord ){
        puts("Eror: command SEARCH_SUBGRODDIT hanya menerima 1 parameter!");
        puts("SEARCH_SUBGRODDIT [SUB]");
        return;
    }

    printf("Menampilkan hasil pencarian subgroddit dengan prefix '%s'...", w.TabWord);
    trie_advanced_search(&trie[1], w.TabWord, SUB);
}

void handle_search_post(){
    ADVWORD(' ');
    Word w = currentWord;
    if( EndWord ){
        puts("Eror: command SEARCH_POST menerima 1 parameter!");
        puts("SEARCH_POST [POST]");
        return;
    }

    ADVWORD(' ');
    if( !EndWord ){
        puts("Eror: command SEARCH_POST hanya menerima 1 parameter!");
        puts("SEARCH_POST [POST]");
        return;
    }

    printf("Menampilkan hasil pencarian post dengan prefix '%s'...", w.TabWord);
    trie_advanced_search(&trie[2], w.TabWord, SUB);
}


// ======================= FEED ==============================
// TODO : add heap push to POST and LOAD


int cmp_asc(const Data_string *a, const Data_string *b) {
    return string_strcmp(a->buffer, b->buffer);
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
        puts("Eror: command SHOW_FEED menerima 2 parameter!");
        puts("SEARCH_SUBGRODDIT [LATEST/NEWEST] [LIMIT]");
        return;
    }

    Heap *h = NULL;
    Comparator cmp;
    if( string_strcmp(w.TabWord,"LATEST") == 0 ){
        *h = heapPostAsc;
        cmp = cmp_asc;
    }
    else if( string_strcmp(w.TabWord,"NEWEST") == 0 ){
        *h = heapPostDes;
        cmp = cmp_des;
    }
    else{
        puts("Eror: Parameter kedua harus bernilai LATEST / NEWEST");
        return;
    }

    ADVWORD(' ');
    w = currentWord;
    if( !IsAllDigit(w) ){
        puts("Eror: [LIMIT] harus bertipe INTEGER");
        return;
    }
    
    ADVWORD(' ');
    if( !EndWord ){
        puts("Eror: command SHOW_FEED hanya menerima 2 parameter!");
        puts("SEARCH_SUBGRODDIT [LATEST/NEWEST] [LIMIT]");
        return;
    }

    boolean temp;
    int lim = WordToInt(w, &temp);
    if( temp == false ){
        puts("Eror: terjadi kesalahan saat memproses heap");
        return;
    }

    if( lim > 1000 ){
        puts("Eror: limit postingan adalah 1000");
        return;
    }

    puts("═════════════════════════════════════════");

    if( h == &heapPostAsc ) printf("Feed %s (sorted by LATEST - newest first)\n", curUser->username);
    else printf("Feed %s (sorted by NEWEST - latest first)\n", curUser->username);

    puts("═════════════════════════════════════════");

    Post* save[lim];
    int cnt = 0;
    while(lim > 0 && h->count > 0 && cnt < 5){
        save[cnt] = top(h);
        pop(h, cmp); 
        lim--;
        if( curUser->following[save[cnt]->author_id] == 0 ) continue;
        cnt++;
        printf("%d. [P%03d] %s (%s) - oleh %s\n",
            cnt,
            save[cnt]->post_id, 
            save[cnt]->title.buffer, 
            save[cnt]->created_at.buffer, 
            get_username_by_id(save[cnt]->author_id));
    }

    for(int i = 0 ; i < cnt ; i++){
        push(h, save[i], cmp);
    }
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
                buffer[buf_idx++] = tolower(c); // Lowercase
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
void handle_trending(List listSubgroddit, List listPost) {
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
    duration_val = word_to_int(currentWord);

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
        if (strcmp(SUBGRODDIT(p)->name, subgroddit_name) == 0) {
            target_sub_id = SUBGRODDIT(p)->subgroddit_id;
            break;
        }
        p = p->next;
    }

    if (target_sub_id == -1) {
        printf("Subgroddit %s belum ditemukan!\n", subgroddit_name);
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
    printf("║                    TRENDING IN %-32s               ║\n", subgroddit_name);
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
                    temp_buf[idx++] = tolower(c);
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
                        temp_buf[idx++] = tolower(c);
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



