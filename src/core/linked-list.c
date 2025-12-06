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

void print_post(int subgroddit_id, char* post_title, int author_id, char* created_at,
                char* content, int upvotes, int downvotes) {
    // Tampilkan isi post
    printf("═══════════════════════════════════════\n");
    printf("[%s] %s\n", find_subgroddit_name_by_id(subgroddit_id), post_title);
    printf("oleh: %s (%s)\n", find_user_username_by_id(author_id), created_at);
    printf("═══════════════════════════════════════\n");
    printf("%s\n\n", content);
    printf("Up: %d   Down: %d\n", upvotes, downvotes);
}
void print_comment_replies(int parent_id, int depth) {
    Address curr = listComment;
    while (curr != NULL) {
        if (COMMENT(curr)->parent_comment_id == parent_id) {
            for (int i = 0; i < depth; i++) printf("   ");
            printf("L-- [%d] (%s) %s\n", COMMENT(curr)->comment_id,
                   find_user_username_by_id(COMMENT(curr)->author_id),
                   COMMENT(curr)->content.buffer);

            for (int i = 0; i < depth + 1; i++) printf("   ");
            printf("Up: %d  Down: %d\n", COMMENT(curr)->upvotes, COMMENT(curr)->downvotes);

            print_comment_replies(COMMENT(curr)->comment_id, depth + 1);
        }
        curr = curr->next;
    }
}


void print_comments_for_post(int post_id) {
    List comments = listComment;
    if (comments == NULL) {
        printf("Belum ada komentar.\n");
        return;
    }
    printf("Komentar:\n");
    Address curr = comments;
    int counter = 1;
    while (curr != NULL)
    {
        // cari root
        if (COMMENT(curr)->post_id == post_id && COMMENT(curr)->parent_comment_id == -1) {
            // print komen
            printf("%d. [%d] (%s) %s\n", counter, COMMENT(curr)->comment_id,
                find_user_username_by_id(COMMENT(curr)->author_id), COMMENT(curr)->content.buffer);
            printf("   Up: %d  Down: %d\n", COMMENT(curr)->upvotes, COMMENT(curr)->downvotes);
            // print replies dari komen root
            print_comment_replies(COMMENT(curr)->comment_id, 1);
            counter++;
        }
        curr = curr->next;
    }
    printf("\n");
}

boolean is_comment_exists(int post_id, int comment_id) {
    List list = listComment;
    Address curr = list;

    while (curr != NULL) {
        if (COMMENT(curr)->post_id == post_id && COMMENT(curr)->comment_id == comment_id) {
            return true;
        }
        curr = curr->next;
    }
    return false;
}

int new_comment_id() {
    int maxId = 0;
    List list = listComment;
    Address curr = list;
    if (list == NULL) {
        return 1;
    }

    while (curr != NULL) {
        if (COMMENT(curr)->comment_id > maxId) {
            maxId = COMMENT(curr)->comment_id;
        }
        curr = curr->next;
    }
    return maxId + 1;
    
}

char* find_subgroddit_name_by_id(int subgroddit_id) {
    List list = listSubgroddit;
    Address curr = list;

    while (curr != NULL) {
        if (SUBGRODDI(curr)->subgroddit_id == subgroddit_id) {
            return SUBGRODDI(curr)->name.buffer;
        }
        curr = curr->next;
    }
    return "ERROR : [NOT FOUND SUBGGRODIT FOR THIS ID]";
}

int find_subgroddit_id_by_name(char* subgroddit_name) {
    List list = listSubgroddit;
    Address curr = list;
    while (curr != NULL) {
        if (string_strcmp(SUBGRODDI(curr)->name.buffer, subgroddit_name) == 0) {
            return SUBGRODDI(curr)->subgroddit_id;
        }
        curr = curr->next;
    }
    return -1; // not found
    
}

char* find_user_username_by_id(int user_id) {
    List list = listUser; 
    Address curr = list;

    while (curr != NULL) {
        if (USER(curr)->user_id == user_id) {
            return USER(curr)->username.buffer;
        }
        curr = curr->next;
    }
    return "ERROR : [USER NOT FOUND]";
}

Subgroddit *find_subgroddit_by_name(List list, const char *name) {
    list = listSubgroddit;
    Address curr = list;
    while (curr != NULL) {
        if (string_strcmp(SUBGRODDI(curr)->name.buffer, (char*)name) == 0) {
            return SUBGRODDI(curr);
        }
        curr = curr->next;
    }
    return NULL;
}

Subgroddit *find_subgroddit_by_id(List list, int id) {
    Node *p = list;
    while (p != NULL) {
        Subgroddit *s = SUBGRODDI(p);
        if (s->subgroddit_id == id) {
            return s;
        }
        p = p->next;
    }
    return NULL;
}

// Data_string *find_subgroddit_name_by_id(List list, int id) {
//     Subgroddit *s = find_subgroddit_by_id(list, id);
//     if (s != NULL) {
//         return &s->name;
//     }
//     return NULL;
// }

int new_post_id() {
    int maxId = 0;
    List list = listPost;
    Address curr = list;
    if (list == NULL) {
        return 1;
    }

    while (curr != NULL) {
        if (POST(curr)->post_id > maxId) {
            maxId = POST(curr)->post_id;
        }
        curr = curr->next;
    }
    return maxId + 1;
    
}

int new_subgroddit_id() {
    subItr++;
    return subItr;
}

void delete_related_votes(List *list, int targetID, TargetType type) {
    if (*list == NULL) return;

    Address curr = *list;
    Address prev = NULL;
    Address temp;

    while (curr != NULL) {
        // Casting info ke tipe Voting agar bisa dibaca field-nya
        if (VOTING(curr)->target_type == type && VOTING(curr)->target_id== targetID) {
            temp = curr;
            if (prev == NULL) {
                *list = curr->next;
                curr = *list;
            } else {
                prev->next = curr->next;
                curr = curr->next;
            }

            if (temp->info != NULL) {
                free(temp->info);
            }
            free(temp);

        } else {
            prev = curr;
            curr = curr->next;
        }
    }
}

void delete_post_by_id(List* list, int postID) {
    if (*list == NULL) {
        printf("Tidak terdapat post sama sekali");
        return;
    }

    Address curr = *list;
    Address prev = NULL;

    while (curr != NULL) {
        if (POST(curr)->post_id == postID) {
            // delete
            if (prev == NULL) {
                *list = curr->next;
            } else {
                prev->next = curr->next;
            }
            free(curr);
            // hapus related votes-nya juga
            delete_related_votes(&listVoting, postID, POST);
            return;
        }
        prev = curr;
        curr = curr->next;
    }
}

void delete_all_comments_by_post_id(List* list, int postID) {
    if (list == NULL || *list == NULL) {
        return;
    }

    Address curr = *list;
    Address prev = NULL;

    while (curr != NULL) {
        Address next = curr->next;

        if (COMMENT(curr)->post_id == postID) {
            int comment_id = COMMENT(curr)->comment_id;

            if (prev == NULL) {
                *list = next;
            } else {
                prev->next = next;
            }

            delete_related_votes(&listVoting, comment_id, COMMENT);

            if (curr->info != NULL) {
                free(curr->info);
            }
            free(curr);

        } else {
            prev = curr;
        }

        curr = next;
    }
}

void delete_comment_replies(int parent_id, int depth) {
    if (listComment == NULL) {
        printf("List Comment Kosong\n");
        return;
    }
    Address curr = listComment;
    Address prev = NULL;
    while (curr != NULL) {
        Address nextNode = curr->next;
        if (COMMENT(curr)->parent_comment_id == parent_id) {
            delete_comment_replies(COMMENT(curr)->comment_id, depth + 1);
            // free
            if (prev == NULL) {
                listComment = nextNode;
            } else {
                prev->next = nextNode;
            }
            delete_related_votes(&listVoting, COMMENT(curr)->comment_id, COMMENT);
            if (curr->info != NULL) {
                free(curr->info);
            }
            free(curr);
            curr = nextNode;

        } else {
            prev =curr;
            curr = nextNode;
        }
    }
}
void delete_comment(Address commentNode) {
    if (commentNode == NULL) {
        printf("Tidak terdapat komentar\n");
        return;
    }
    delete_comment_replies(COMMENT(commentNode)->comment_id, 1);
    delete_related_votes(&listVoting, COMMENT(commentNode)->comment_id, COMMENT);
    if (listComment == commentNode) {
        listComment = commentNode->next;
    } else {
        Address p = listComment;
        Address prev = NULL;
        while (p != NULL && p != commentNode) {
            prev = p;
            p = p->next;
        }
        
        if (prev != NULL && p == commentNode) {
            prev->next = commentNode->next;
        }
    }

    if (commentNode->info != NULL) {
        free(commentNode->info);
    }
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