#ifndef PARSER_KARAKTER_H
#define PARSER_KARAKTER_H

#include "include-all.h"
#define MARKPARSE '\0'
/* State Mesin */
extern char ccParse;
extern boolean eopParse;
void STARTPARSE(char* filename);
/* Mesin siap dioperasikan. Pita disiapkan untuk dibaca. Karakter pertama yang ada pada pita posisinya adalah pada jendela.
 I.S.: sembarang
 F.S.: cc adalah karakter pertama pada pita
 Jika cc != MARK maka eop akan padam (false)
 Jika cc = MARK maka eop akan menyala (true) */
void ADVPARSE();
/* Pita dimajukan satu karakter.
 I.S.: Karakter pada jendela = cc, cc != MARK
 F.S.: cc adalah karakter berikutnya dari cc yang lama,
 cc mungkin = MARK
 Jika cc = MARK maka eop akan menyala (true) */

#endif