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
void push_back(List* list, void* data) {
    Node* newData = create_node(data);
    
    // Empty list
    if (*list == NULL) {
        *list = newData;
        return;
    }

    Node* temp = *list;
    while (temp->next != NULL) {
        temp = temp->next;
    }

    temp->next = newData;
}