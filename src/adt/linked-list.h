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
#define SUBGRODDIT(node) ((Subgroddit*)((node)->info))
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

char* get_username_by_id(int target_id);

void clear_list(List* l);

#endif