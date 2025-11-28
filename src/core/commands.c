#include "../adt/commands.h"
#include "../adt/graph.h"
#include "../adt/mesinkata.h"
#include "../adt/commands.h"
#include "../adt/adt-string.h"
#include "../adt/adt-sederhana.h"
#include <time.h>

void handle_register(){
    if( loggedIn == true ){
        printf("Anda tidak dapat melakukan registrasi karena");
        printf("telah login sebagai %s\n", curUser->username.buffer);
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
    
    char usernameInput[256];
    WordToString(currentWord, usernameInput);
    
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
    *newUser =  createUser(userCount, usernameInput, currentWord.TabWord, 0, time(NULL));
    push_back(&listUser, newUser);
    printf("Akun dengan username %s berhasil didaftarkan! Silahkan gunakan perintah LOGIN untuk mengakses fitur-fitur Groddit", usernameInput);
}

void handle_login(){
    // Handl kasus jika sudah login
    if( loggedIn ){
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
        puts("\nPassword yang diinput salah!\n");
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