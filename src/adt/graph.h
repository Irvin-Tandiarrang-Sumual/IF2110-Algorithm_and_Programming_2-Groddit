#ifndef GRAPH_H
#define GRAPH_H

#include <stdlib.h>
#include "linked-list.h"

#define ASCII_SIZE 256

// ================================ Trie Data Structure ======================================

typedef struct TrieNode{
    struct TrieNode* adj[ASCII_SIZE];
} TrieNode;

typedef struct Trie {
    TrieNode* root;
} Trie;

typedef enum{
    NAME,
    SUB,
    POST,
} TrieType;
 
extern Trie trie[3];

// ==============================================================================================

void follow(User* user,User* other);

void unfollow(User* user,User* other);

void display_followers(User* user);

void display_following(User* user);

// ===================================== Trie Methods ==========================================

void trie_insert(Trie* t, char* c);

Trie* trie_create();

TrieNode* trie_create_node();

#endif