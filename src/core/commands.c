#include "../adt/commands.h"
#include "../adt/graph.h"
#include "../adt/mesinkata.h"
#include "../adt/commands.h"
#include "../adt/string.h"
#include "../adt/adt-sederhana.h"
#include <time.h>

// ======================================= F03 =======================================
// Feature: User Authentication (Register, Login, Logout)
// ===================================================================================

void handle_register(){
    if( loggedIn == true ){
        printf("Anda tidak dapat melakukan registrasi karena");
        printf("telah login sebagai %s\n", curUser->username);
        return;
    }

    ADVWORD(' ');
    // Argumen berlebih
    if( !EndWord ){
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
    while(check != NULL){
        if( strcmp(USER(check)->username,currentWord.TabWord) == 0 ){
            printf("Maaf, username %s sudah terdaftar :(. Harap pilih username yang lain\n", currentWord.TabWord);
            return;
        }
    }

    // Password requirement
    puts("Masukkan kata sandi:");
    STARTWORD('\n');

    // Password validity check
    if( currentWord.Length < 8 || currentWord.Length > 20 ){
        puts("Password tidak memenuhi kriteria!");
        puts("Panjang password harus diantara 8-20 karakter.");
        return;
    }

    // Successful register
    User* newUser = malloc(sizeof(User));
    userCount++;
    *newUser =  createUser(userCount, usernameInput.TabWord, currentWord.TabWord, 0, time(NULL));
    push_back(&listUser, newUser);
    printf("Akun dengan username %s berhasil didaftarkan! Silahkan gunakan perintah LOGIN untuk mengakses fitur-fitur Groddit", usernameInput.TabWord);
}

void handle_login(){
    // Handl kasus jika sudah login
    if( loggedIn ){
        printf("Anda telah login sebagai %s\n", curUser->username);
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
    while(t != NULL && strcmp(USER(t)->username,currentWord.TabWord) != 0)
        t = t->next;
    
    if( t == NULL ){
        puts("Eror: username tidak ditemukan!\n");
        return;
    }

    // Match password
    puts("Masukkan kata sandi:");
    STARTWORD('\n');

    if( strcmp(USER(t)->username,currentWord.TabWord) == 0 ){
        puts("\nLogin berhasil, selamat datang di Groddit!\n");
        loggedIn = true;
        curUser = t->info;
    }
    else{
        pust("\nPassword yang diinput salah!\n");
    }
}

void handle_logout(){
    // Handle kasus belum login
    if(!loggedIn){
        puts("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n\n");
        return;
    }

    // Logout
    curUser = NULL;
    loggedIn = false;
}

// ======================================= F02 =======================================
// Feature: Exit / Quit
// ===================================================================================

void handle_quit(){
    puts("Anda telah keluar dari program Groddit.\n");
    exit(0);
}

// ======================================= F04 =======================================
// Feature: User Profile
// ===================================================================================

void handle_profile(){
    // Get input name
    ADVWORD(' ');
    if( EndWord ){
        puts("Eror: command PROFILE memerlukan input username!");
        puts("PROFILE [USERNAME]");
        return;
    }
    Word name = currentWord;
    ADVWORD(' ');
    if( !EndWord ){
        puts("Eror : command Profile hanya menerima 1 parameter!");
        puts("PROFILE [USERNAME]");
        return;   
    }

    // Find user name in list
    List l = listUser;
    while( l != NULL && strcmp(USER(l)->username, name.TabWord)  != 0){
        l = l->next;
    }
    if( l == NULL ){
        printf("Tidak ada pengguna dengan username %s. Harap periksa masukan Anda!", name.TabWord);
        return;
    }

    // Display profile user
    struct tm *temp = localtime(&USER(l)->created_at);
    printf("USER PROFILE: %s\n", USER(l)->username);
    printf("---------------------");
    printf("ID: %s", USER(l)->user_id);
    printf("Karma: %d", USER(l)->karma);
    printf("Account Created: %04d/%02d/%02d %02d:%02d:%02d\n",
       temp->tm_year + 1900, temp->tm_mon + 1, temp->tm_mday,
       temp->tm_hour, temp->tm_min, temp->tm_sec);
 
    if( curUser->following[USER(l)->uID] ){
        puts("\nAnda mengikuti pengguna ini.\n");
    }
    else{
        puts("\nAnda tidakmengikuti pengguna ini.\n");
    }

    // TODO : Post terbaru

    puts("---------------------");
}

// ======================================= F08 =======================================
// Feature: Voting (Upvote / Downvote / Undo)
// ===================================================================================

void handle_upvote_post(){
    if( loggedIn == true ){
        printf("Anda tidak dapat melakukan registrasi karena");
        printf("telah login sebagai %s\n", curUser->username);
        return;
    }

    ADVWORD(' ');
    if( EndWord ){
        puts("Eror: command UPVOTE_POST hanya menerima 1 parameter!");
        puts("UPVOTE_POST [POST_ID]");
    }

    Word postID = currentWord;
    int pID = getIDVal(postID);

    ADVWORD(' ');
    if( !EndWord ){
        puts("Eror: command UPVOTE_POST hanya menerima 1 parameter!");
        puts("UPVOTE_POST [POST_ID]");
        return;
    }

    // Cek apakah post sudah ada
    List temp = listPost;
    while( temp != NULL ){
        if( POST(temp)->post_id == pID) break;
        temp = temp->next;
    }

    // Post tidak ditemukan
    if( temp == NULL ){
        printf("Post dengan ID %s tidak ditemukan!\n", postID.TabWord);
        return;
    }

    // Post ditemukan dan post adalah milik user
    if( POST(temp)->author_id == curUser->uID ){
        puts("Anda tidak dapat memberikan vote pada post Anda sendiri!");
        return;
    }

    // Cek apakah sudah melakukan voting
    temp = listVoting;
    while( temp != NULL ){
        if( VOTING(temp)->target_id == pID && VOTING(temp)->user_id == curUser->uID && VOTING(temp)->target_type == POST ){
            if( VOTING(temp)->vote_type == UPVOTE ){
                printf("Anda sudah memberikan upvote pada post [P%03d]\n", VOTING(temp)->target_id);
            }
            else{
                POST(temp)->downvotes -= 1;
                POST(temp)->upvotes += 1;
                VOTING(temp)->vote_type = DOWNVOTE;
                printf("Vote Anda pada post [P%03d] berhasil diubah menjadi upvote.\n", VOTING(temp)->target_id);
            }
            return;
        }
        temp = temp->next;
    }

    // User belum ada melakukan VOTING pada post
    POST(temp)->upvotes += 1;
    Voting* newData = malloc(sizeof(Voting));
    *newData = createVoting(curUser->uID, POST, pID, UPVOTE);
    push_back(&listVoting,newData);
}

void handle_downvote_post(){
    if( !loggedIn ){
        printf("Anda belum login! Silahkan login terlebih dahulu.\n");
        return;
    }

    ADVWORD(' ');
    if( EndWord ){
        puts("Eror: command DOWNVOTE_POST hanya menerima 1 parameter!");
        puts("DOWNVOTE_POST [POST_ID]");
        return;
    }

    Word postID = currentWord;
    int pID = getIDVal(postID);

    ADVWORD(' ');
    if( !EndWord ){
        puts("Eror: command DOWNVOTE_POST hanya menerima 1 parameter!");
        puts("DOWNVOTE_POST [POST_ID]");
        return;
    }

    // Cek apakah post sudah ada
    List temp = listPost;
    while( temp != NULL ){
        if( POST(temp)->post_id == pID) break;
        temp = temp->next;
    }

    // Post tidak ditemukan
    if( temp == NULL ){
        printf("Post dengan ID %s tidak ditemukan!\n", postID.TabWord);
        return;
    }

    // Post ditemukan dan post adalah milik user
    if( POST(temp)->author_id == curUser->uID ){
        puts("Anda tidak dapat memberikan vote pada post Anda sendiri!");
        return;
    }

    // Cek apakah sudah melakukan voting
    List temp2 = listVoting;
    while( temp2 != NULL ){
        // Cek voting user ini terhadap post ini
        if( VOTING(temp2)->target_id == pID && VOTING(temp2)->user_id == curUser->uID && VOTING(temp2)->target_type == POST ){
            
            if( VOTING(temp2)->vote_type == DOWNVOTE ){
                printf("Anda sudah memberikan downvote pada post [P%03d]\n", VOTING(temp2)->target_id);
            }
            else {
                POST(temp)->downvotes += 1;
                POST(temp)->upvotes -= 1;
                VOTING(temp2)->vote_type = DOWNVOTE;
                printf("Vote Anda pada post [P%03d] berhasil diubah menjadi downvote.\n", VOTING(temp2)->target_id);
            }
            return;
        }
        temp2 = temp2->next;
    }

    Voting* newData = malloc(sizeof(Voting));
    *newData = createVoting(curUser->uID, POST, pID, DOWNVOTE);
    push_back(&listVoting, newData);
    POST(temp)->downvotes += 1;
    printf("Berhasil memberikan downvote pada post [P%03d].\n", pID);
}

void handle_upvote_comment(){
    if( !loggedIn ){
        printf("Anda belum login! Silahkan login terlebih dahulu.\n");
        return;
    }

    ADVWORD(' ');
    if( EndWord ){
        puts("Eror: command UPVOTE_COMMENT menerima 2 parameter!");
        puts("UPVOTE_COMMENT [POST_ID] [COMMENT_ID]");
        return;
    }

    Word postID = currentWord;
    int pID = getIDVal(postID);

    ADVWORD(' ');
    if( EndWord ){
        puts("Eror: command UPVOTE_COMMENT menerima 2 parameter!");
        puts("UPVOTE_COMMENT [POST_ID] [COMMENT_ID]");
        return;
    }

    Word commentID = currentWord;
    int cID = getIDVal(commentID);

    ADVWORD(' ');
    if( !EndWord ){
        puts("Eror: command UPVOTE_COMMENT hanya menerima 2 parameter!");
        puts("UPVOTE_COMMENT [POST_ID] [COMMENT_ID]");
        return;
    }

    // Cek apakah comment sudah ada
    List temp = listComment;
    while( temp != NULL ){
        if( COMMENT(temp)->comment_id == cID) break;
        temp = temp->next;
    }

    // Comment tidak ditemukan
    if( temp == NULL ){
        printf("Comment dengan ID %s tidak ditemukan!\n", commentID.TabWord);
        return;
    }

    // Comment ditemukan dan comment adalah milik user
    if( COMMENT(temp)->author_id == curUser->uID ){
        puts("Anda tidak dapat memberikan vote pada komentar Anda sendiri!");
        return;
    }

    // Cek apakah sudah melakukan voting
    List temp2 = listVoting;
    while( temp2 != NULL ){
        // Cek voting user ini terhadap comment ini
        if( VOTING(temp2)->target_id == cID && VOTING(temp2)->user_id == curUser->uID && VOTING(temp2)->target_type == COMMENT ){
            
            if( VOTING(temp2)->vote_type == UPVOTE ){
                printf("Anda sudah memberikan upvote pada comment [C%03d]\n", VOTING(temp2)->target_id);
            }
            else {
                COMMENT(temp)->upvotes += 1;
                COMMENT(temp)->downvotes -= 1;
                VOTING(temp2)->vote_type = UPVOTE;
                printf("Vote Anda pada comment [C%03d] berhasil diubah menjadi upvote.\n", VOTING(temp2)->target_id);
            }
            return;
        }
        temp2 = temp2->next;
    }

    Voting* newData = malloc(sizeof(Voting));
    *newData = createVoting(curUser->uID, COMMENT, cID, UPVOTE);
    push_back(&listVoting, newData);
    COMMENT(temp)->upvotes += 1;
    printf("Berhasil memberikan upvote pada comment [C%03d].\n", cID);
}

void handle_downvote_comment(){
    if( !loggedIn ){
        printf("Anda belum login! Silahkan login terlebih dahulu.\n");
        return;
    }

    ADVWORD(' ');
    if( EndWord ){
        puts("Eror: command DOWNVOTE_COMMENT hanya menerima 1 parameter!");
        puts("DOWNVOTE_COMMENT [COMMENT_ID]");
        return;
    }

    Word commentID = currentWord;
    int cID = getIDVal(commentID);

    ADVWORD(' ');
    if( !EndWord ){
        puts("Eror: command DOWNVOTE_COMMENT hanya menerima 1 parameter!");
        puts("DOWNVOTE_COMMENT [COMMENT_ID]");
        return;
    }

    // Cek apakah comment sudah ada
    List temp = listComment;
    while( temp != NULL ){
        if( COMMENT(temp)->comment_id == cID) break;
        temp = temp->next;
    }

    // Comment tidak ditemukan
    if( temp == NULL ){
        printf("Comment dengan ID %s tidak ditemukan!\n", commentID.TabWord);
        return;
    }

    // Comment ditemukan dan comment adalah milik user
    if( COMMENT(temp)->author_id == curUser->uID ){
        puts("Anda tidak dapat memberikan vote pada komentar Anda sendiri!");
        return;
    }

    // Cek apakah sudah melakukan voting
    List temp2 = listVoting;
    while( temp2 != NULL ){
        // Cek voting user ini terhadap comment ini
        if( VOTING(temp2)->target_id == cID && VOTING(temp2)->user_id == curUser->uID && VOTING(temp2)->target_type == COMMENT ){
            
            if( VOTING(temp2)->vote_type == DOWNVOTE ){
                printf("Anda sudah memberikan downvote pada comment [C%03d]\n", VOTING(temp2)->target_id);
            }
            else {
                COMMENT(temp)->downvotes += 1;
                COMMENT(temp)->upvotes -= 1;
                VOTING(temp2)->vote_type = DOWNVOTE;
                printf("Vote Anda pada comment [C%03d] berhasil diubah menjadi downvote.\n", VOTING(temp2)->target_id);
            }
            return;
        }
        temp2 = temp2->next;
    }

    Voting* newData = malloc(sizeof(Voting));
    *newData = createVoting(curUser->uID, COMMENT, cID, DOWNVOTE);
    push_back(&listVoting, newData);
    COMMENT(temp)->downvotes += 1;
    printf("Berhasil memberikan downvote pada comment [C%03d].\n", cID);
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

void handle_undo_vote_comment(){
    if( !loggedIn ){
        printf("Anda belum login! Silahkan login terlebih dahulu.\n");
        return;
    }

    ADVWORD(' ');
    if( EndWord ){
        puts("Eror: command UNDO_COMMENT hanya menerima 1 parameter!");
        puts("UNDO_COMMENT [COMMENT_ID]");
        return;
    }

    Word commentID = currentWord;
    int cID = getIDVal(commentID);

    ADVWORD(' ');
    if( !EndWord ){
        puts("Eror: command UNDO_COMMENT hanya menerima 1 parameter!");
        puts("UNDO_COMMENT [COMMENT_ID]");
        return;
    }

    // Cari Comment
    List tempComment = listComment;
    while( tempComment != NULL ){
        if( COMMENT(tempComment)->comment_id == cID) break;
        tempComment = tempComment->next;
    }

    if( tempComment == NULL ){
        printf("Comment dengan ID %s tidak ditemukan!\n", commentID.TabWord);
        return;
    }

    // Cari Voting di listVoting dan Hapus
    List prev = NULL;
    List curr = listVoting;
    boolean found = false;

    while( curr != NULL ){
        // Cek kecocokan
        if( VOTING(curr)->user_id == curUser->uID && VOTING(curr)->target_id == cID && VOTING(curr)->target_type == COMMENT ) {
            
            found = true;
            
            // Kembalikan counter pada Comment
            if( VOTING(curr)->vote_type == UPVOTE ){
                COMMENT(tempComment)->upvotes -= 1;
            } else { // DOWNVOTE
                COMMENT(tempComment)->downvotes -= 1;
            }

            // Hapus entry
            if( prev == NULL ){
                listVoting = curr->next;
            } else {
                prev->next = curr->next;
            }

            free(curr->info);
            free(curr);
            
            printf("Vote pada comment [C%03d] berhasil dibatalkan.\n", cID);
            break;
        }

        prev = curr;
        curr = curr->next;
    }

    if( !found ){
        printf("Anda belum memberikan vote pada comment [C%03d].\n", cID);
    }
}