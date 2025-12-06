#ifndef LOAD_H
#define LOAD_H
#include "boolean.h"

extern boolean initLoad;

boolean loadComment(char* filename);
boolean loadSocial(char* filename);
boolean loadSubgroddit(char* filename);
boolean loadVoting(char* filename);
boolean loadPost(char* filename);
boolean loadUser(char* filename);
boolean LOAD();


#endif