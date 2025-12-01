#ifndef ALGO_H
#define ALGO_H

#include "../adt/linked-list.h"


typedef int (*Comparator)(void* a, void* b);

void list_sort(List* l, Comparator cmp);

int min(int a,int b);

int max(int a,int b);

#endif