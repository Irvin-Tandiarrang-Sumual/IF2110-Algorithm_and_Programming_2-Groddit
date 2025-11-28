#include "../adt/graph.h"
#include "../adt/boolean.h"
#include "../utils/algorithms.h"
#include <stdio.h>

// ========================= Helper struct ====================================
typedef struct {
    int cnt;
    User* user;
} Pair;

Pair* make_pair(int cnt, User* user) {
    Pair* p = (Pair*)malloc(sizeof(Pair));
    p->cnt = cnt;
    p->user = user;
    return p;
}

int cmp_pair(void* a, void* b) {
    return ((Pair*)b)->cnt - ((Pair*)a)->cnt;
}
// ============================================================================

void follow(User* user,User* other){
    // Check if the user is already followed or not
    if( user->following[other->uID] != NULL ) {
        printf("Anda sudah mengikuti %s.\n", other->username.buffer);
        return;
    }
    user->following[other->uID] = other;
    other->follower[user->uID] = user;
}

void unfollow(User* user,User* other){
    if( user->following[other->uID] != NULL ) {
        printf("Anda belum mengikuti %s\n", other->username.buffer);
        return;
    }
    user->following[other->uID] = NULL;
    other->follower[user->uID] = NULL;
}

void display_followers(User* user){
    printf("Pengikut %s:\n", user->username.buffer);
    for(int cnt = 0 ; cnt < MAXUSER ; cnt++){
        if( user->follower[cnt] == NULL ) continue;
        printf("%d. %s\n", cnt, (char*)(user->follower[cnt]->username.buffer));
    }
    return;
}

void display_following(User* user){
    printf("Pengikut %s:\n", user->username.buffer);
    for(int cnt = 0 ; cnt < MAXUSER ; cnt++){
        if( user->following[cnt] == NULL ) continue;
        printf("%d. %s\n", cnt, (char*)(user->following[cnt]->username.buffer));
    }
    return;
}

// ASSUMPTION : A friend B jika A follow B
void recommendation(User* user) {
    List queue = NULL, l = NULL;
    push_back(&queue, user);
    
    // Inisialisasi untuk BFS
    boolean vis[MAXUSER];
    int depth[MAXUSER];
    for (int i = 0; i < MAXUSER; i++) {
        vis[i] = false;
        depth[i] = -1;
    }
    
    vis[user->uID] = true;
    depth[user->uID] = 0;
    
    // Lakukan BFS sampai kedalaman 3
    while (empty(queue) == false) {
        User* currentUser = USER(queue);
        int id = currentUser->uID;
        
        if (depth[id] >= 3) {
            pop_front(&queue);
            continue;
        }
        
        for (int i = 0; i < MAXUSER; i++) {
            User* neighbour = currentUser->following[i];
            if (neighbour != NULL ) {
                int uID = neighbour->uID;
                if (vis[uID] == false) {
                    vis[uID] = true;
                    depth[uID] = depth[id] + 1;
                    push_back(&queue, neighbour);
                    push_back(&l, neighbour);
                }
            }
        }
        pop_front(&queue);
    }
    
    // Mencatat teman dari current user
    // Friend = Saling follow
    boolean isFriend[MAXUSER];
    for (int i = 0; i < MAXUSER; i++) {
        isFriend[i] = false;
    }

    for (int i = 0; i < MAXUSER; i++) {
        if (user->following[i] != NULL && user->follower[i] != NULL ) {
            isFriend[i] = true; 
        }
    }

    // Hitung jumlah teman yang mutual
    List tl = l, res = NULL;
    while (tl != NULL) {
        User* potentialUser = USER(tl);
        int id = potentialUser->uID;

        // Skip perhitungan bagi yang sudah di follow
        if (isFriend[id]) {
            tl = tl->next;
            continue;
        }

        int cnt = 0;
        
        for (int i = 0; i < MAXUSER; i++) {
            User* friendOfPotential = potentialUser->following[i];

            if (friendOfPotential != NULL) {
                int uID = friendOfPotential->uID;
                // Cek apakah orang tsb adalah teman kita (dan bukan kita sendiri)
                // friendOfPotential harus juga follow friendOfPotential (mutal follow => friend)
                if (uID != user->uID && isFriend[uID] && potentialUser->follower[uID] != NULL ) {
                    cnt++;
                }
            }
        }
        
        push_back(&res, make_pair(cnt, potentialUser));
        tl = tl->next;
    }

    // Sortir daftar rekomendasi berdasarkan jumlah mutual
    list_sort(&res, cmp_pair);
    List print = res;
    int len = length(res);
    
    for (int i = 0; i < min(len, 10); i++) {
        if( ((Pair*)print->info)->cnt == 0 ) continue;
        printf("%d. %s (%d mutual connections)\n", i + 1, ((Pair*)print->info)->user->username.buffer, ((Pair*)print->info)->cnt);
        print = print->next;
    }

    // Clean the list
    List cleaner = res;
    while (cleaner != NULL) {
        Pair* p = (Pair*)cleaner->info;
        free(p);
        cleaner = cleaner->next;
    }

    while (!empty(res)) {
        pop_front(&res); 
    }
}

// ===================================== Trie Methods ============================================

void trie_insert(TrieNode* t, char* c){
    TrieNode* temp = t;
    if(temp->adj[(int)*c] == NULL){
        TrieNode* newNode = trie_create_node();
        temp->adj[(int)*c] = newNode;
    }
    if( *c == '\0' ) return;
    trie_insert(temp->adj[(int)*c],c+1);
}

Trie* trie_create(){
    Trie* t = (Trie*) malloc(sizeof(Trie));
    t->root = trie_create_node();
    return t;
}

TrieNode* trie_create_node(){
    TrieNode* newNode = malloc(sizeof(TrieNode));
    for(int i = 0 ; i < ASCII_SIZE ; i++){
        newNode->adj[i] = NULL;
    }
    return newNode;
}

// ========================================= Advanced Search ====================================

void trie_advanced_search(Trie* t,char* c,TrieType type){
    TrieNode *temp = trie_search(t, c, type);
    if( temp == NULL ) return; // No prefix found
    List suffixes = NULL;
    trie_generate_suffix(temp,&suffixes,c);
}

TrieNode* trie_search(Trie* t,char* c,TrieType type){
    TrieNode* temp = t->root;
    char* str = c;
    while( *c != '\0' ){
        if( temp->adj[(int)*c] == NULL ){
            switch(type){
                case NAME:
                    printf("Tidak terdapat pengguna dengan prefix username: %s\n", str);
                    break;
                case SUB:
                    printf("Tidak terdapat subgroddit dengan prefix: %s\n", str);
                    break;
                case TRIEPOST:
                    printf("Tidak terdapat postingan dengan  prefix: %s\n", str);
                    break;
            }
            return NULL;
        }
        temp = temp->adj[(int)*c];
        c++;
    }
    return temp;
}

void trie_generate_suffix(TrieNode* t, List* l,char* pref) {
    TrieNode* temp = t;
    for (int i = 0; i < ASCII_SIZE; i++) {
        if (i == 0 && temp->adj[i] != NULL) {
            printf("%s", pref);
            list_print(*l);
        }
        if (i != 0 && temp->adj[i] != NULL) {
            char* newChar = (char*)malloc(sizeof(char));
            *newChar = i;
            push_back(l, newChar);
            trie_generate_suffix(temp->adj[i], l, pref);
            
            void* dataToFree = pop_back_get_info(l);
            free(dataToFree);
        }
    }
}
