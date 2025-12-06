#ifndef GRAPH_H
#define GRAPH_H

#include <stdlib.h>
#include "linked-list.h"

#define ASCII_SIZE 256

// ================================ Trie Data Structure ======================================

typedef struct TrieNode{
    struct TrieNode* adj[ASCII_SIZE];
    char *data; 
} TrieNode;

typedef struct Trie {
    TrieNode* root;
} Trie;

typedef enum{
    NAME,
    SUB,
    POSTS,
} TrieType;
 
extern Trie trie[3];

// ==============================================================================================

void follow(User* user,User* other);

void unfollow(User* user,User* other);

void display_followers(User* user);

void display_following(User* user);

void display_following(User* user);

void recommendation(User* user);

// ===================================== Trie Methods ==========================================

void trie_insert(TrieNode *t, char *c, char *info);

Trie *trie_create();

TrieNode *trie_create_node();

TrieNode *trie_search(Trie *t, char *c, TrieType type);

void trie_generate_suffix(TrieNode *t, List *l, char *pref, TrieType type, int *cnt);

void trie_advanced_search(Trie *t, char *c, TrieType type);

TrieNode *trie_search(Trie *t, char *c, TrieType type);

void trie_generate_suffix(TrieNode *t, List *l, char *pref, TrieType type, int *cnt);

// =================================== Heap =====================================================
typedef int (*Comparator)(Post*, Post*);

typedef struct Heap {
    Post **data;
    int count;
    int capacity;
} Heap;

extern Heap* heapPostAsc;
extern Heap* heapPostDes;

Heap* create_heap(int capacity);

Post* top(Heap *h);

void swap(Post **a, Post **b);

void push(Heap *h, Post *p, Comparator cmp);

Post* pop(Heap *h, Comparator cmp);

void delete_post_from_heap(Heap *h, int postID, Comparator cmp);

#endif