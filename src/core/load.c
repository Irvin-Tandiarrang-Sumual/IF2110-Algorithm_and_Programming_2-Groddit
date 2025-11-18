#include "../adt/include-all.h"



boolean loadComment(char* filename) {
    STARTKATAPARSE(filename);
    for (int i = 0 ; i < 7 ; i++) {
        ADVKATAPARSE();
    }

    while (endKataParse == false) {
        Comment *c = malloc(sizeof(Comment));
        c->comment_id = kataToIntParse(currentKataParse);
        ADVKATAPARSE();
        copyWordParse(&c->post_id, currentKataParse);
        ADVKATAPARSE();
        copyWordParse(&c->author_id, currentKataParse);
        ADVKATAPARSE();
        c->parent_comment_id = kataToIntParse(currentKataParse);
        ADVKATAPARSE();
        copyWordParse(&c->content, currentKataParse);
        ADVKATAPARSE();
        c->upvotes = kataToIntParse(currentKataParse);
        ADVKATAPARSE();
        c->downvotes = kataToIntParse(currentKataParse);
        ADVKATAPARSE();
    }
    
    return true;
}
boolean loadSocial(char* filename);
boolean loadSubgroddit(char* filename);
boolean loadVoting(char* filename);
boolean loadPost(char* filename);
boolean loadUser(char* filename);
