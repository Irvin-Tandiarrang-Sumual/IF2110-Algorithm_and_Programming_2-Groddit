#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include <stdlib.h>
// #include "adt-sederhana.h"
// #include "include-all.h"

// extern List listComment, listSocial, listSubgroddit, listVoting,
//             listVoting, listPost, listUser;
#include "adt-sederhana.h"
#include "boolean.h"
#include <stdio.h>

#define COMMENT(node)  ((Comment*)((node)->info))
#define SOCIAL(node)   ((Social*)((node)->info))
#define SUBGRODDI(node) ((Subgroddit*)((node)->info))
#define VOTING(node)   ((Voting*)((node)->info))
#define POST(node)     ((Post*)((node)->info))
#define USER(node)     ((User*)((node)->info))

// ==================================== LINKED LIST PRIMITIVES ==================================== 

typedef struct Node *Address;

extern int postItr, userItr, commentItr, subItr;

typedef struct Node{
    void* info;
    Address next;
} Node;

typedef Address List;

extern List listComment, listSocial, listSubgroddit, listVoting,
            listPost, listUser;

// ========================================= LIST METHODS =========================================

// Membuat node baru dengan data dari parameter
Node* create_node(void* data);

// Mengembalikan elemen terakhir pada list
Node* back(List list);

// Menambahkan elemen baru pada akhir list
void push_back(List* list,void* data);

// Menghapus suatu key pada linked list
void list_delete(List *L, void *key);

boolean empty(List l);

void pop_front(List* list);

int length(List list);

void pop_back(List* list);

void* pop_back_get_info(List* list) ;

void list_print(List list);

void print_post(int subgroddit_id, char* post_title, int author_id, char* created_at,
                char* content, int upvotes, int downvotes);

void print_comment_replies(int parentID, int level);

void print_comments_for_post(int post_id);

boolean is_comment_exists(int post_id, int comment_id);

int new_comment_id();

char* find_subgroddit_name_by_id(int subgroddit_id);

int find_subgroddit_id_by_name(char* subgroddit_name); // not found = -1

Subgroddit *find_subgroddit_by_name(List list, const char *name);

Subgroddit *find_subgroddit_by_id(List list, int id);

// Data_string *find_subgroddit_name_by_id(List list, int id);

char* find_user_username_by_id(int user_id);

int new_post_id();

int new_subgroddit_id();

void delete_post_by_id(List* list, int postID);

void delete_all_comments_by_post_id(List* list, int postID);

void delete_related_votes(List *list, int targetID, TargetType type);

void delete_comment_replies(int parent_id, int depth);

void delete_comment(Address commentNode);

char* get_username_by_id(int target_id);

void clear_list(List* l);
#endif