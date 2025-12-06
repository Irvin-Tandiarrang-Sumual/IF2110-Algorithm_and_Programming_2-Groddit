#include "interface.h"

// static void delay_ms(int ms) {
//     clock_t start = clock();
//     clock_t duration = (clock_t)((ms / 1000.0) * CLOCKS_PER_SEC);
//     while ((clock() - start) < duration);
// }

void color(Color c) {
    switch (c) {
        case red:     printf("\033[31m"); break;
        case green:   printf("\033[32m"); break;
        case yellow:  printf("\033[33m"); break;
        case blue:    printf("\033[34m"); break;
        case magenta: printf("\033[35m"); break;
        case cyan:    printf("\033[36m"); break;
        case white:   printf("\033[37m"); break;
        case reset:
        default:      printf("\033[0m");  break;
    }
}

/* BOLD */
void bold() {
    printf("\033[1m");
}

void bold_off() {
    printf("\033[22m");   
}

/* ITALIC */
void italic() {
    printf("\033[3m");
}

void italic_off() {
    printf("\033[23m");
}

/* UNDERLINE */
void underline() {
    printf("\033[4m");
}

void underline_off() {
    printf("\033[24m");
}

void interface_logo_welcome(){
    fputs("                                                              ....-*/+..                            \n", stdout);
    fputs("                                                            ....-#%%%%/*-....                       \n", stdout);
    fputs("                                                           ...-#%%#:..+%%/=....                     \n", stdout);
    fputs("                                                        ....:#%%%-      -#%/+:..... ...:......      \n", stdout);
    fputs("                                                        ..:#%%/+..      ...:+/#=..=*%%%%###+:       \n", stdout);
    fputs("                                                        .:%%%%=...         ...+%%%%/*-......:+-.    \n", stdout);
    fputs("                                                     ...=%%/#. .           ...-%%*.... .. ... .-. ..\n", stdout);
    fputs("                                                      .=%%/+...            ..=%%+....          .*-..\n", stdout);
    fputs("                                      . ..           .:%%@*...              :#/=....         .. -*..\n", stdout);
    fputs("                                      . ..........   .*#%%-.               .:#/..             ...#: \n", stdout);
    fputs("                      ...-+*####*+==+*###*+++=+++*****%%/#:......           :#/:.            ....#:.\n", stdout);
    fputs("                      :#/#-....+/#+:.....................-+#%%#=..          .=/*..           .. #*..\n", stdout);
    fputs("                   .:%%*....=/+..                          ...:+#/*-....   ...+/*....         .*#...\n", stdout);
    fputs("               ....+/#:..:**:. ..                          ..... .-+/#=... . ..-%%+..........-#=.. .\n", stdout);
    fputs("               ..:%%*..:**..                                       ..+%%%%/#*-...+%%#+-::-=#/*...   \n", stdout);
    fputs("                .#/*..++.                                         .=#*+-:::=+#%%/+...-+*#*=..       \n", stdout);
    fputs("               .+%%:-#-..                                        .-:... ..... ..-*/*:..... ...      \n", stdout);
    fputs("               .*%%+#.....:.....                                 ....            ..+/-              \n", stdout);
    fputs("               .:*/*:..=*:=#=..                .... ..            ..             .  -/+. .          \n", stdout);
    fputs("               ..+*.. +*..#/#...               ..:---:...                           .:/+...         \n", stdout);
    fputs("            .. .=+...-#:.-%%-...              .+/#*==+##-..                         ..-/-..         \n", stdout);
    fputs("              .--..../*.-%%=....            .:%%-.......*#..                        ...+* .         \n", stdout);
    fputs("             .:-   .:/+:#/+..               .*/-..      ./=.                        ...=*..         \n", stdout);
    fputs("             .=.    .%%%%-..                -#/...      .*-.                        ...++..         \n", stdout);
    fputs("             .=.    .%%%%-..                -#/...      .*-.                        ...++..         \n", stdout);
    fputs("            ....  ..  ..                    .#/*..  ... :-.                          .++...         \n", stdout);
    fputs("            .:.                             .:%%/+:..:-*-                           .+#...          \n", stdout);
    fputs("            ::                                 :#%%%%#*-.               ...   ......++..            \n", stdout);
    fputs("            .=.                                 ...::....               .:.   ...:+/-..             \n", stdout);
    fputs("            .+..                                                        ..-+**#*+-*/-               \n", stdout);
    fputs("          .  -+...                                                      ... ...  .*/-               \n", stdout);
    fputs("         ...:=/:...                                                              ./#:               \n", stdout);
    fputs("       .  =%%/##=.                                                             . -/+.               \n", stdout);
    fputs("      ...+/#. .-#*.                                                           . .#/-                \n", stdout);
    fputs("      ..-/*.   .:#*-.....                                                      .+/=..               \n", stdout);
    fputs("      ..+/-     ..#/#=.                                                       .=/+..                \n", stdout);
    fputs("       .*/:..  ...:%%/#=.....                                              ...#/+.                  \n", stdout);
    fputs("      ..+/=..   ...+%%%%/*:.......                                         .-%%=..                  \n", stdout);
    fputs("       .:#/..     ..=%%##%%/*-.....                                     ..-#/*....                  \n", stdout);
    fputs("         -/+....  ....%%%##%%%%%#:.........                      ......:*%%#:.                      \n", stdout);
    fputs("         .-/=..   .....=****/==*%%%%#+-:..                       ..-=#%%#=.....                     \n", stdout);
    fputs("          .=/= .          :#-.. ..:-*%%%%#*=-:.............:-=*##%%%%+-.                            \n", stdout);
    fputs("         ...=/*...       .*+....  .. ...-*%%%%%%%%%%%%%%%%%%%%/#=.......                            \n", stdout);
    fputs("            .:##:..      =*:.           .... ..:-==+++=---:..=-..                                   \n", stdout);
    fputs("            ...=/+. . . .#=..            ..... .... ....  ....*+..                                  \n", stdout);
    fputs("             . . :/*.  .=#...                   ..--..      ..=#/:                                  \n", stdout);
    fputs("                  .:*/+:#+...                     :*:.        :##*..                                \n", stdout);
    fputs("                  ....:=/-..                      .-+.        .+/#:..                               \n", stdout);
    fputs("                      .:*: ..                     .:*:...      :%%=                                 \n", stdout);
    fputs("                      .:*:...                     ..+#...      ./+..                                \n", stdout);
    fputs("                      ..*=...                     ..-....      .*/*..                               \n", stdout);
    fputs("                      ..++ ..                       -/:..       */*..                               \n", stdout);
    fputs("                      ...+..                      ..-/..      ..*/#.                                \n", stdout);
}


void interface_welcome(){
    color(red);
    interface_logo_welcome();
    color(reset);
    color(yellow);
    printf("  .-_'''-.   .-------.        ,-----.     ______      ______     .-./`) ,---------. .---.\n");
    printf(" '_( )_   |  |  _ _   |     .'  .-,  '.  |    _ `''. |    _ `''. | .-.')|          \\   /\n");
    printf("|(_ o _)|  ' | ( ' )  |    / ,-.|  | _ | | _ | ) _  || _ | ) _  |/ `-' | `--.  ,---'|   |\n");
    printf(". (_,_)/___| |(_ o _) /   ;  |  '_ /  | :|( ''_'  ) ||( ''_'  ) | `-'`""    |  |    | / \n");
    printf("|  |  .-----.| (_,_).' __ |  _`,/ | _/  || . (_) `. || . (_) `. | .---.     :__:     v   \n");
    printf("'  |  '-   .'|  || |  |  |: (  '|_/ |   ;|(_    ._) '|(_    ._) ' |   |     (_I_)    _ _ \n");
    printf(" |  `-'`   | |  | | `'   / | ` /  |  ) / |  (_.|.' / |  (_./|.' / |   |    (_(=)_)  (_I_) \n");
    printf("  |        / |  |  |    /   '. |_/``'''  |       .   |       .    |   |     (_I_)  (_(=)_)\n");
    printf("   `'-...-'  ''-'   `'-'      '-----'    '-----'`    '-----'`     '---'     '---'   (_I_)\n");
    color(reset);
}

void interface_goodbye(){
    color(magenta);
    printf("  .-_'''-.       ,-----.        ,-----.     ______      _______      ____     __   .-''-.                                           \n");
    printf(" '_( )_   |    .'  .-,  '.    .'  .-,  '.  |    _ `''. |  ____  |    |   |   /  /.'_ _   |                                          \n");
    printf("|(_ o _)|  '  / ,-.|  | _ |  / ,-.|  | _ | | _ | ) _  || |    | |     |  _. /  '/ ( ` )   '                                         \n");
    printf(". (_,_)/___| ;  |  '_ /  | :;  |  '_ /  | :|( ''_'  ) || |____/ /      _( )_ .'. (_ o _)  |                                         \n");
    printf("|  |  .-----.|  _`,/ | _/  ||  _`,/ | _/  || . (_) `. ||   _ _ '.  ___(_ o _)' |  (_,_)___|                                         \n");
    printf("'  |  '-   .': (  '|_/ |   ;: (  '|_/ |   ;|(_    ._) '|  ( ' )  ||   |(_,_)'  '  |   .---.                                         \n");
    printf(" |  `-'`   |  | ``/  |  ) /  | ``/  |  ) / |  (_.|.' / | (_{;}_) ||   `-'  /    |  `-'    /                                         \n");
    printf("  |        /   '. |_/```.'    '. |_/```.'  |       .'  |  (_,_)  / |      /      |       /                                          \n");
    printf("   `'-...-'      '-----'        '-----'    '-----'`    /_______.'   `-..-'        `'-..-'                                           \n");
    color(reset);
}

void interface_login(){
    color(blue);
    bold();
    italic();
    printf("====================================================\n");
    printf("||                    LOGIN                       ||\n");
    printf("====================================================\n");
    bold_off();
    italic_off();
    color(reset);
}

void interface_register(){
    color(blue);
    bold();
    italic();
    printf("====================================================\n");
    printf("||                   REGISTER                     ||\n");
    printf("====================================================\n");
    bold_off();
    italic_off();
    color(reset);
}

void interface_profile(){
    color(magenta);
    bold();
    italic();
    printf("====================================================\n");
    printf("||                    PROFILE                     ||\n");
    printf("====================================================\n");
    bold_off();
    italic_off();
    color(reset);
}

void interface_post(){
    color(magenta);
    bold();
    italic();
    printf("====================================================\n");
    printf("||                      POST                      ||\n");
    printf("====================================================\n");
    bold_off();
    italic_off();
    color(reset);
}

void interface_view_post(){
    color(magenta);
    bold();
    italic();
    printf("====================================================\n");
    printf("||                   VIEW POST                    ||\n");
    printf("====================================================\n");
    bold_off();
    italic_off();
    color(reset);
}

void interface_delete_post(){
    color(magenta);
    bold();
    italic();
    printf("====================================================\n");
    printf("||                  DELETE POST                   ||\n");
    printf("====================================================\n");
    bold_off();
    italic_off();
    color(reset);
}

void interface_create_subgroddit(){
    color(magenta);
    bold();
    italic();
    printf("====================================================\n");
    printf("||               CREATE SUBGRODDIT                ||\n");
    printf("====================================================\n");
    bold_off();
    italic_off();
    color(reset);
}

void interface_view_subgroddit(){
    color(magenta);
    bold();
    italic();
    printf("====================================================\n");
    printf("||                VIEW SUBGRODDIT                 ||\n");
    printf("====================================================\n");
    bold_off();
    italic_off();
    color(reset);
}

void interface_comment(){
    color(magenta);
    bold();
    italic();
    printf("====================================================\n");
    printf("||                    COMMENT                     ||\n");
    printf("====================================================\n");
    bold_off();
    italic_off();
    color(reset);
}

void interface_delete_comment(){
    color(magenta);
    bold();
    italic();
    printf("====================================================\n");
    printf("||                 DELETE COMMENT                 ||\n");
    printf("====================================================\n");
    bold_off();
    italic_off();
    color(reset);
}

void interface_upvote_post(){
    color(magenta);
    bold();
    italic();
    printf("====================================================\n");
    printf("||                  UPVOTE POST                   ||\n");
    printf("====================================================\n");
    bold_off();
    italic_off();
    color(reset);
}

void interface_downvote_post(){
    color(magenta);
    bold();
    italic();
    printf("====================================================\n");
    printf("||                 DOWNVOTE POST                  ||\n");
    printf("====================================================\n");
    bold_off();
    italic_off();
    color(reset);
}

void interface_undo_vote_post(){
    color(magenta);
    bold();
    italic();
    printf("====================================================\n");
    printf("||                 UNDO VOTE POST                 ||\n");
    printf("====================================================\n");
    bold_off();
    italic_off();
    color(reset);
}

void interface_upvote_comment(){
    color(magenta);
    bold();
    italic();
    printf("====================================================\n");
    printf("||                UPVOTE COMMENT                  ||\n");
    printf("====================================================\n");
    bold_off();
    italic_off();
    color(reset);
}

void interface_downvote_comment(){
    color(magenta);
    bold();
    italic();
    printf("====================================================\n");
    printf("||                DOWNVOTE COMMENT                ||\n");
    printf("====================================================\n");
    bold_off();
    italic_off();
    color(reset);
}

void interface_undo_vote_comment(){
    color(magenta);
    bold();
    italic();
    printf("====================================================\n");
    printf("||               UNDO VOTE COMMENT                ||\n");
    printf("====================================================\n");
    bold_off();
    italic_off();
    color(reset);
}

void interface_follow(){
    color(magenta);
    bold();
    italic();
    printf("====================================================\n");
    printf("||                    FOLLOW                      ||\n");
    printf("====================================================\n");
    bold_off();
    italic_off();
    color(reset);
}

void interface_unfollow(){
    color(magenta);
    bold();
    italic();
    printf("====================================================\n");
    printf("||                   UNFOLLOW                     ||\n");
    printf("====================================================\n");
    bold_off();
    italic_off();
    color(reset);
}

void interface_followers(){
    color(magenta);
    bold();
    italic();
    printf("====================================================\n");
    printf("||                   FOLLOWERS                    ||\n");
    printf("====================================================\n");
    bold_off();
    italic_off();
    color(reset);
}

void interface_following(){
    color(magenta);
    bold();
    italic();
    printf("====================================================\n");
    printf("||                   FOLLOWING                    ||\n");
    printf("====================================================\n");
    bold_off();
    italic_off();
    color(reset);
}

void interface_save(){
    color(magenta);
    bold();
    italic();
    printf("====================================================\n");
    printf("||                     SAVE                       ||\n");
    printf("====================================================\n");
    bold_off();
    italic_off();
    color(reset);
}

void interface_load(){
    color(magenta);
    bold();
    italic();
    printf("====================================================\n");
    printf("||                     LOAD                       ||\n");
    printf("====================================================\n");
    bold_off();
    italic_off();
    color(reset);
}

void interface_show_feed(){
    color(magenta);
    bold();
    italic();
    printf("====================================================\n");
    printf("||                   SHOW FEED                    ||\n");
    printf("====================================================\n");
    bold_off();
    italic_off();
    color(reset);
}

void interface_trending(){
    color(magenta);
    bold();
    italic();
    printf("====================================================\n");
    printf("||                   TRENDING                     ||\n");
    printf("====================================================\n");
    bold_off();
    italic_off();
    color(reset);
}

void interface_search_user(){
    color(magenta);
    bold();
    italic();
    printf("====================================================\n");
    printf("||                  SEARCH USER                   ||\n");
    printf("====================================================\n");
    bold_off();
    italic_off();
    color(reset);
}

void interface_search_post(){
    color(magenta);
    bold();
    italic();
    printf("====================================================\n");
    printf("||                 SEARCH POST                    ||\n");
    printf("====================================================\n");
    bold_off();
    italic_off();
    color(reset);
}

void interface_search_subgroddit(){
    color(magenta);
    bold();
    italic();
    printf("====================================================\n");
    printf("||               SEARCH SUBGRODDIT                ||\n");
    printf("====================================================\n");
    bold_off();
    italic_off();
    color(reset);
}

void interface_friend_recommendation(){
    color(magenta);
    bold();
    italic();
    printf("====================================================\n");
    printf("||             FRIEND RECOMMENDATION              ||\n");
    printf("====================================================\n");
    bold_off();
    italic_off();
    color(reset);
}

// int main(){
//     interface_welcome();
//     interface_goodbye();
//     interface_login();
// }
