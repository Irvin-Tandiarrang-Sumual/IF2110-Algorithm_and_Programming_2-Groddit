#ifndef COMMANDS_H
#define COMMANDS_H

typedef void (*CommandHandler)(void); 

extern int NUM_COMMANDS = 12; // TODO : adjust amount of commands

extern  Command commands[] = {
    // F03
    { "REGISTER",     handle_register,         "Registers a new user"},
    { "LOGIN",        handle_login,            "Logs the user in" },
    { "LOGOUT",       handle_logout,           "Registers a new user" },
    { "EXIT",         handle_quit,             "Exits the program"},
    // F04
    { "PROFILE",      handle_profile,          "Displays the profile of a user"},
    // F05
    { "POST",         handle_post,             "Creates a new post"},
    { "VIEW_POST",    handle_view_post,        "Display selected post"},
    { "DELETE_POST",  handle_delete_post,      "Deletes the selected post"},
    // F06
    { "CREATE_SUBGRODDIT", handle_create_subgroddit, "Creates a new subgroddit"},
    { "VIEW_SUBGRODDIT",   handle_view_subgroddit,   "Displays a subgroddit"},
    // F07
    { "COMMENT",        handle_comment,          "Create a new comment"},
    { "DELETE_COMMENT", handle_delete_comment,   "Delete a comment" },
    /* TODO : Continue */
};

typedef struct Command {
    char *name;
    CommandHandler handler;
    char *help_text;
} Command;

#endif