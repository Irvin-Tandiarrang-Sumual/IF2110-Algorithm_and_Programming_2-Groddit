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
    List adj = user->following;
    // Check if the user is already followed or not
    while( adj != NULL ){
        if( strcmp((char*)(adj->info),other->username) == 0 ){
            printf("Anda sudah mengikuti %s.\n", other->username);
            return;
        }
        adj = adj->next;
    }

    push_back(&(other->follower), user);
    push_back(&(user->following), other);
}

void unfollow(User* user,User* other){
    List adj = user->following;
    int found = 0;
    // Check if the user is already followed or not
    while( adj != NULL ){
        if( strcmp((char*)(adj->info),other->username) == 0 ){
            found = 1;
            break;
        }
        adj = adj->next;
    }

    if( found == 0 ){
        printf("Anda belum mengikuti %s\n", other->username);
    }
    list_delete(&(other->follower), user);
    list_delete(&(user->following), other);
}

void display_followers(User* user){
    printf("Pengikut %s:\n", user->username);
    List temp = user->follower;
    int cnt = 1;
    while( temp != NULL ){
        printf("%d. %s\n", cnt, (char*)(temp->info));
        cnt++;
        temp = temp->next;
    }
    return;
}

void display_following(User* user){
    printf("%s mengikuti:\n", user->username);
    List temp = user->following;
    int cnt = 1;
    while( temp != NULL ){
        printf("%d. %s\n", cnt, (char*)temp->info);
        cnt++;
        temp = temp->next;
    }
    return;
}

// ASSUMPTION : A friend B jika A follow B
void recommendation(User* user){
    List adj = user->following;
    List queue = NULL, l = NULL;
    push_back(&queue, user);

    // Create a visited array
    boolean vis[MAXUSER];
    int depth[MAXUSER]; depth[user->uID] = 0;
    for(int i = 0; i < MAXUSER; i++){
        vis[i] = false;

    }
    // Breadth first search until depth 3
    while( empty(queue) == false ){
        List temp = USER(queue)->following;
        int id = USER(queue)->uID;
        if( depth[id] < 3 ) {
            while( temp != NULL ){
                int uID = USER(temp)->uID; 
                if(vis[uID] == false){
                    vis[uID] = true;
                    depth[uID] = depth[id] + 1;
                    push_back(&queue, temp->info);
                    push_back(&l, temp->info);
                }
                temp = temp->next;
            }
            pop_front(&queue);
        }
    }

    // Create a list of the current user's friend
    boolean isFriend[MAXUSER]; for(int i = 0 ; i < MAXUSER ; i++) isFriend[i] = false;
    while( adj != NULL ){
        isFriend[USER(adj)->uID] = true;
        adj = adj->next;
    }

    // Count the number of followed friend
    List tl = l, res = NULL;
    while( tl != NULL ){
        int id = USER(tl)->uID;
        if( isFriend[id] ){
            tl = tl->next;
            continue;
        }
        int cnt = 0;
        List temp = USER(tl)->following;
        while( temp != NULL ){
            int uID = USER(temp)->uID;
            if( uID != user->uID && isFriend[uID] ){
                cnt++;
            }
            temp = temp->next;
        }
        push_back(&res,make_pair(cnt,USER(tl)));
        tl = tl->next;
    }

    // Sort the list
    list_sort(&res, cmp_pair);
    List print = res;
    int len = length(res);
    for(int i = 0; i < min(len,10) ; i++){
        printf("%d. %s (%d mutual connections)\n", i+1, ((Pair*)print->info)->user->username, ((Pair*)print->info)->cnt);
        print = print->next;
    }

    // Cleaning to avoid memory leak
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

void trie_insert(Trie* t, char* c){
    TrieNode* temp = t->root;
    if(temp->adj[*c] == NULL){
        TrieNode* newNode = trie_create_node();
        temp->adj[*c] = newNode;
    }
    if( c == '\0' ) return;
    trie_insert(temp->adj[*c],c+1);
}

Trie* trie_create(){
    Trie* t = (Trie*) malloc(sizeof(Trie));
    t->root = trie_create_node;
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

TrieNode* trie_search(Trie* t,char* c,TrieType type){
    TrieNode* temp = t->root;
    char* str = c;
    while( *c != '\0' ){
        if( temp->adj[*c] == NULL ){
            switch(type){
                case NAME:
                    printf("Tidak terdapat pengguna dengan prefix username: %s\n", str);
                    break;
                case SUB:
                    printf("Tidak terdapat subgroddit dengan prefix: %s\n", str);
                    break;
                case POST:
                    printf("Tidak terdapat postingan dengan  prefix: %s\n", str);
                    break;
            }
            return NULL;
        }
        temp = temp->adj[*c];
        c++;
    }
    return temp;
}

void trie_generate_suffix(TrieNode* t, List* l) {
    if (t == NULL) return;
    
    TrieNode* temp = t;
    for (int i = 0; i < ASCII_SIZE; i++) {
        if (i == 0 && temp->adj[i] != NULL) {
            list_print(*l);
        }
        if (i != 0 && temp->adj[i] != NULL) {
            char* newChar = (char*)malloc(sizeof(char));
            *newChar = i;
            push_back(l, newChar);
            trie_generate_suffix(temp->adj[i], l);
            
            void* dataToFree = pop_back_get_info(l);
            free(dataToFree);
        }
    }
}