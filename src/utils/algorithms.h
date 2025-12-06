#ifndef ALGO_H
#define ALGO_H

#include "../adt/linked-list.h"

// WARN : changed comparator to comparatorlist
typedef int (*ComparatorList)(void* a, void* b);

void list_sort(List* l, ComparatorList cmp);

int min(int a,int b);

int max(int a,int b);

#endif