#include "../adt/linked-list.h"

// ========================================= LIST METHODS =========================================

// Membuat node baru dengan data dari parameter
Node* create_node(void* data){
    Node* node = (Node*) malloc(sizeof(Node));
    node->info = data;
    node->next = NULL;
    return node;
}

// Mengembalikan elemen terakhir pada list
Node* back(List list){
    // Empty list case
    if( list == NULL ){
        return NULL;
    }

    Node* temp = list;
    while( temp->next != NULL ){
        temp = temp->next;
    }
    return temp;
}

// Menambahkan elemen baru pada akhir list
void push_back(List* list,void* data){
    if (*list == NULL) {
        *list = create_node(data);
        return;
    }

    Node* temp = back(*list);
    temp->next = create_node(data);
}