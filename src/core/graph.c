#include "../adt/adt-sederhana.h"   // for struct User, MAXUSER, boolean, Data_string
#include "../adt/graph.h"           // for List, Trie, TrieNode, TrieType, USER, list_* helpers, ASCII_SIZE
#include "../utils/algorithms.h"    // for min, list_sort, list_print, etc.
#include <stdio.h>
#include <stdlib.h>

// ========================= Helper struct ====================================
typedef struct {
    int cnt;
    User *user;
} Pair;

Pair *make_pair(int cnt, User *user) {
    Pair *p = (Pair *) malloc(sizeof(Pair));
    p->cnt = cnt;
    p->user = user;
    return p;
}

int cmp_pair(void *a, void *b) {
    return ((Pair *) b)->cnt - ((Pair *) a)->cnt;
}
// ============================================================================

void follow(User *user, User *other) {
    // Check if the user is already following or not
    if (user->following[other->uID] != NULL) {
        printf("Anda sudah mengikuti %s.\n", other->username.buffer);
        return;
    }

    user->following[other->uID] = other;
    other->follower[user->uID] = user;
    printf("Anda sekarang mengikuti %s.\n", other->username.buffer);
}

void unfollow(User *user, User *other) {
    // User must already be following to unfollow
    if (user->following[other->uID] == NULL) {
        printf("Anda belum mengikuti %s\n", other->username.buffer);
        return;
    }

    user->following[other->uID] = NULL;
    other->follower[user->uID] = NULL;
    printf("Anda berhenti mengikuti %s.\n", other->username.buffer);
}

void display_followers(User *user) {
    printf("Pengikut %s:\n", user->username.buffer);
    for (int cnt = 0; cnt < MAXUSER; cnt++) {
        if (user->follower[cnt] == NULL) continue;
        printf("%d. %s\n", cnt, user->follower[cnt]->username.buffer);
    }
}

void display_following(User *user) {
    printf("Mengikuti %s:\n", user->username.buffer);
    for (int cnt = 0; cnt < MAXUSER; cnt++) {
        if (user->following[cnt] == NULL) continue;
        printf("%d. %s\n", cnt, user->following[cnt]->username.buffer);
    }
}

// ASSUMPTION : A is friend with B jika A follow B dan B follow A
void recommendation(User *user) {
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
    while (!empty(queue)) {
        User *currentUser = USER(queue);
        int id = currentUser->uID;

        if (depth[id] >= 3) {
            pop_front(&queue);
            continue;
        }

        for (int i = 0; i < MAXUSER; i++) {
            User *neighbour = currentUser->following[i];
            if (neighbour != NULL) {
                int uID = neighbour->uID;
                if (!vis[uID]) {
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
        if (user->following[i] != NULL && user->follower[i] != NULL) {
            isFriend[i] = true;
        }
    }

    // Hitung jumlah mutual friend
    List tl = l, res = NULL;
    while (tl != NULL) {
        User *potentialUser = USER(tl);
        int id = potentialUser->uID;

        // Skip yang sudah jadi friend
        if (isFriend[id] || id == user->uID) {
            tl = tl->next;
            continue;
        }

        int cnt = 0;

        for (int i = 0; i < MAXUSER; i++) {
            User *friendOfPotential = potentialUser->following[i];

            if (friendOfPotential != NULL) {
                int uID = friendOfPotential->uID;
                // Cek apakah orang tsb adalah teman kita (mutual follow) dan bukan kita sendiri
                if (uID != user->uID && isFriend[uID] &&
                    potentialUser->follower[uID] != NULL) {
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

    int printed = 0;
    for (int i = 0; i < len && printed < 10 && print != NULL; i++) {
        Pair *p = (Pair *) print->info;
        if (p->cnt > 0) {
            printf("%d. %s (%d mutual connections)\n",
                   printed + 1,
                   p->user->username.buffer,
                   p->cnt);
            printed++;
        }
        print = print->next;
    }

    // Clean the list (Pair*)
    List cleaner = res;
    while (cleaner != NULL) {
        Pair *p = (Pair *) cleaner->info;
        free(p);
        cleaner = cleaner->next;
    }

    while (!empty(res)) {
        pop_front(&res);
    }
}

// ===================================== Trie Methods ============================================

TrieNode *trie_create_node();

void trie_insert(TrieNode *t, char *c, char *info) {
    TrieNode *temp = t;

    if (temp->adj[(int) *c] == NULL) {
        TrieNode *newNode = trie_create_node();
        temp->adj[(int) *c] = newNode;
    }
    
    if (*c == '\0') {
        if (info != NULL) {
            temp->adj[(int) *c]->data = (char *) malloc((string_length(info) + 1) * sizeof(char));
            string_copy(temp->adj[(int) *c]->data, info);
        }
        return;
    }
    
    trie_insert(temp->adj[(int) *c], c + 1, info);
}

Trie *trie_create() {
    Trie *t = (Trie *) malloc(sizeof(Trie));
    t->root = trie_create_node();
    return t;
}

TrieNode *trie_create_node() {
    TrieNode *newNode = (TrieNode *) malloc(sizeof(TrieNode));
    for (int i = 0; i < ASCII_SIZE; i++) {
        newNode->adj[i] = NULL;
    }
    newNode->data = NULL;
    return newNode;
}

// ========================================= Advanced Search ====================================

TrieNode *trie_search(Trie *t, char *c, TrieType type);
void trie_generate_suffix(TrieNode *t, List *l, char *pref, TrieType type, int *cnt);

void trie_advanced_search(Trie *t, char *c, TrieType type) {
    TrieNode *temp = trie_search(t, c, type);
    if (temp == NULL) return; 
    
    List suffixes = NULL;
    
    int cnt = 0;
    trie_generate_suffix(temp, &suffixes, c, type, &cnt);
}

TrieNode *trie_search(Trie *t, char *c, TrieType type) {
    TrieNode *temp = t->root;
    char *str = c;
    while (*c != '\0') {
        if (temp->adj[(int) *c] == NULL) {
            switch (type) {
                case NAME:
                    printf("Tidak terdapat pengguna dengan prefix username: %s\n", str);
                    break;
                case SUB:
                    printf("Tidak terdapat subgroddit dengan prefix: %s\n", str);
                    break;
                case POSTS:
                    printf("Tidak terdapat postingan dengan prefix: %s\n", str);
                    break;
            }
            return NULL;
        }
        temp = temp->adj[(int) *c];
        c++;
    }
    return temp;
}

void trie_generate_suffix(TrieNode *t, List *l, char *pref, TrieType type, int *cnt) {
    TrieNode *temp = t;
    
    for (int i = 0; i < ASCII_SIZE; i++) {
        if (i == 0 && temp->adj[i] != NULL) {
            (*cnt)++;
            
            if (type == POSTS && temp->adj[i]->data != NULL) {
                printf("%d. [%s] %s", *cnt, temp->adj[i]->data, pref);
            } else {
                printf("%d. %s", *cnt, pref);
            }
            
            list_print(*l);
            printf("\n");
        }
        
        if (i != 0 && temp->adj[i] != NULL) {
            char *newChar = (char *) malloc(sizeof(char));
            *newChar = (char) i;
            push_back(l, newChar);
            
            trie_generate_suffix(temp->adj[i], l, pref, type, cnt);

            void *dataToFree = pop_back_get_info(l);
            free(dataToFree);
        }
    }
}

// ============================ HEAP ===============================
// TODO : initate heap with capacity 1000
Heap* create_heap(int capacity) {
    Heap *h = (Heap*) malloc(sizeof(Heap));
    h->data = (Post**) malloc(sizeof(Post*) * (capacity + 1));
    h->count = 0;
    h->capacity = capacity;
    return h;
}

Post* top(Heap *h) {
    if (h->count == 0) return NULL;
    return h->data[1];
}

void swap(Post **a, Post **b) {
    Post *temp = *a;
    *a = *b;
    *b = temp;
}

void push(Heap *h, Post *p, Comparator cmp) {
    if (h->count == h->capacity) {
        h->capacity *= 2;
        h->data = (Post**) realloc(h->data, sizeof(Post*) * (h->capacity + 1));
    }

    h->count++;
    int current = h->count;
    h->data[current] = p;

    while (current > 1) {
        int parent = current / 2;
        if (cmp(h->data[current], h->data[parent]) > 0) {
            swap(&h->data[current], &h->data[parent]);
            current = parent;
        } else {
            break;
        }
    }
}

Post* pop(Heap *h, Comparator cmp) {
    if (h->count == 0) return NULL;

    Post *root = h->data[1];
    h->data[1] = h->data[h->count];
    h->count--;

    int current = 1;
    while (2 * current <= h->count) {
        int left = 2 * current;
        int right = 2 * current + 1;
        int largest = current;

        if (left <= h->count && cmp(h->data[left], h->data[largest]) > 0) {
            largest = left;
        }

        if (right <= h->count && cmp(h->data[right], h->data[largest]) > 0) {
            largest = right;
        }

        if (largest != current) {
            swap(&h->data[current], &h->data[largest]);
            current = largest;
        } else {
            break;
        }
    }

    return root;
}

void delete_post_from_heap(Heap *h, int postID, Comparator cmp) {
    if (h->count == 0) return;

    int idx = -1;
    for (int i = 1; i <= h->count; i++) {
        if (h->data[i]->post_id == postID) {
            idx = i;
            break;
        }
    }

    if (idx == -1) return;

    h->data[idx] = h->data[h->count];
    
    h->count--;

    if (idx > h->count) return;

    int current = idx;
    boolean shifted_up = false;

    while (current > 1) {
        int parent = current / 2;
        if (cmp(h->data[current], h->data[parent]) > 0) {
            swap(&h->data[current], &h->data[parent]);
            current = parent;
            shifted_up = true;
        } else {
            break;
        }
    }

    if (shifted_up) return;

    current = idx;
    while (2 * current <= h->count) {
        int child = 2 * current;
        
        if (child < h->count && cmp(h->data[child + 1], h->data[child]) > 0) {
            child++;
        }

        if (cmp(h->data[child], h->data[current]) > 0) {
            swap(&h->data[current], &h->data[child]);
            current = child;
        } else {
            break;
        }
    }
}