#ifndef GRAPH_H
#define GRAPH_H

#include <stdlib.h>
#include "linked-list.h"

void follow(User* user,User* other);

void unfollow(User* user,User* other);

void display_followers(User* user);

void display_following(User* user);

#endif