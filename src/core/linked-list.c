#include "../adt/linked-list.h"
#include <stdio.h>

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

boolean empty(List l){
    if( l == NULL ) return true;
    return false;
}

// Menghapus elemen terakhir pada list
void pop_back(List* list) {
    if (*list == NULL) {
        return;
    }

    if ((*list)->next == NULL) {
        free(*list);
        *list = NULL;
        return;
    }

    Address temp = *list;
    while (temp->next->next != NULL) {
        temp = temp->next;
    }

    Address deleteNode = temp->next;
    temp->next = NULL;
    free(deleteNode); 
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

void list_print(List list){
    List temp = list;
    while(temp != NULL){
        printf("%c", *((char*)temp->info));
        temp = temp->next;
    }
    printf("\n");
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

void* pop_back_get_info(List* list) {
    if (*list == NULL) {
        return NULL;
    }

    void* info_data = NULL;

    if ((*list)->next == NULL) {
        info_data = (*list)->info;
        free(*list);
        *list = NULL;
        return info_data;
    }

    Address temp = *list;
    while (temp->next->next != NULL) {
        temp = temp->next;
    }

    Address deleteNode = temp->next;
    info_data = deleteNode->info;
    temp->next = NULL;
    free(deleteNode); 
    
    return info_data;
}

char* get_username_by_id(int target_id) {
    List p = listUser; 

    while (p != NULL) {
        User* currentUser = USER(p); 
        if (currentUser->user_id == target_id) {
            return currentUser->username.buffer; 
        }
        p = p->next; 
    }
    return "Unknown User"; 
}

void clear_list(List* l) {
    Address p = *l;
    Address temp;

    while (p != NULL) {
        temp = p; 
        p = p->next;
        
        if (temp->info != NULL) {
            free(temp->info); 
        }
        free(temp);
    }
    *l = NULL;
}