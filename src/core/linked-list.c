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

void list_delete(List *L, void *key) {
    Address curr = *L;
    Address prev = NULL;

    while (curr != NULL) {
        if (curr->info == key) {

            if (prev == NULL)
                *L = curr->next;
            else
                prev->next = curr->next;

            // free(curr->info); Might cause memory leak
            free(curr);
            return;
        }

        prev = curr;
        curr = curr->next;
    }
}

boolean empty(List l){
    if( l == NULL ) return true;
    return false;
}

void pop_front(List* list) {
    if (*list == NULL) {
        return;
    }

    Address temp = *list;
    
    *list = (*list)->next;
    free(temp);
}

int length(List list) {
    int count = 0;
    Address temp = list;

    while (temp != NULL) {
        count++;
        temp = temp->next; 
    }

    return count;
}