#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include <stdlib.h>
// #include "adt-sederhana.h"
#include "include-all.h"

// extern List listComment, listSocial, listSubgroddit, listVoting,
//             listVoting, listPost, listUser;

#define COMMENT(node)  ((Comment*)((node)->info))
#define SOCIAL(node)   ((Social*)((node)->info))
#define SUBGRODDI(node) ((Subgroddit*)((node)->info))
#define VOTING(node)   ((Voting*)((node)->info))
#define POST(node)     ((Post*)((node)->info))
#define USER(node)     ((User*)((node)->info))

// ==================================== LINKED LIST PRIMITIVES ==================================== 

typedef struct Node *Address;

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
// {
//     Node* node = (Node*) malloc(sizeof(Node));
//     node->info = data;
//     node->next = NULL;
//     return node;
// }

// Mengembalikan elemen terakhir pada list
Node* back(List list);
// {
//     // Empty list case
//     if( list == NULL ){
//         return NULL;
//     }

//     Node* temp = list;
//     while( temp->next != NULL ){
//         temp = temp->next;
//     }
//     return temp;
// }

// Menambahkan elemen baru pada akhir list
void push_back(List* list,void* data);
// {
//     if (*list == NULL) {
//         *list = create_node(data);
//         return;
//     }

//     Node* temp = back(*list);
//     temp->next = create_node(data);
// }

// Menghapus suatu key pada linked list
void list_delete(List *L, void *key);
// {
//     Address curr = *L;
//     Address prev = NULL;

//     while (curr != NULL) {
//         if (curr->info == key) {

//             if (prev == NULL)
//                 *L = curr->next;
//             else
//                 prev->next = curr->next;

//             // free(curr->info); Might cause memory leak
//             free(curr);
//             return;
//         }

//         prev = curr;
//         curr = curr->next;
//     }
// }

boolean empty(List l);
// {
//     if( l == NULL ) return true;
//     return false;
// }

// boolean empty(List l){
//     return (l == NULL);
// }

void pop_front(List* list);
// {
//     if (*list == NULL) {
//         return;
//     }

//     Address temp = *list;
    
//     *list = (*list)->next;
//     free(temp);
// }

int length(List list);
// {
//     int count = 0;
//     Address temp = list;

//     while (temp != NULL) {
//         count++;
//         temp = temp->next; 
//     }

//     return count;
// }
#endif