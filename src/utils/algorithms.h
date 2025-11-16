#ifndef ALGO_H
#define ALGO_H

#include "../adt/linked-list.h"


typedef int (*Comparator)(void* a, void* b);

void list_sort(List* l, Comparator cmp);
// {
//     List head = *l;

//     int len = length(*l);

//     if (len <= 1) {
//         return;
//     }

//     int mid = len / 2;
//     List left = head;
//     List right;
    
//     List temp = head;
//     for (int i = 0; i < mid - 1; i++) {
//         temp = temp->next;
//     }

//     right = temp->next;
//     temp->next = NULL;  

//     list_sort(&left, cmp);
//     list_sort(&right, cmp);

//     List newHead = NULL;
//     List tail = NULL;

//     while (left != NULL && right != NULL) {
//         if (cmp(left->info, right->info) <= 0) {
//             if (newHead == NULL) {
//                 newHead = left;
//             } else {
//                 tail->next = left;
//             }
//             tail = left;
//             left = left->next;
//         } else {
//             if (newHead == NULL) {
//                 newHead = right;
//             } else {
//                 tail->next = right;
//             }
//             tail = right;
//             right = right->next;
//         }
//     }

//     if (left != NULL) {
//         if (newHead == NULL) {
//             newHead = left;
//         } else {
//             tail->next = left;
//         }
//     } else if (right != NULL) {
//         if (newHead == NULL) {
//             newHead = right;
//         } else {
//             tail->next = right;
//         }
//     }

//     *l = newHead;
// }

int min(int a,int b);
// {
//     if( a < b ) return a;
//     return b;
// }

int max(int a,int b);
// {
//     if( a > b) return a;
//     return b;
// }

#endif