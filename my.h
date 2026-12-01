/*
** EPITECH PROJECT, 2026
** My_sudo
** File description:
** my.h file
*/

#ifndef MY_H_
    #define MY_H_

    #include <unistd.h>
    #include <stdio.h>
    #include <stdlib.h>
    #include <termios.h>

typedef struct user_t {
    uid_t uid;
    gid_t gid;
    char *uid_str;
    char *passwd_line;
    char **passwd_line_separate;
    char *name;
    char **group_names;
    char **group_ids;
} user_t;

typedef struct shadow_line_t {
    char *line;
    char **line_separated;
} shadow_line_t;

typedef struct terminal_t {
    struct termios old;
    struct termios new_no_echo;
} terminal_t;

typedef struct data_t {
    char *group_opt;
    char **command;
    user_t caller;
    user_t target;
    shadow_line_t shadow;
    terminal_t terminal;
} data_t;


//basic_function
void my_putstr(char const *str);
void my_putchar(char c);
int my_strcmp(char const *s1, char const *s2);
int my_strlen(char const *str);
char *my_str_add_malloc_basereturn(char *str_base, char *str_to_add);
int my_strncmp(char const *s1, char const *s2, int n);
char *my_nbr_to_str(int nb);
int my_getnbr(char *nb_str);
int tab_len(char **tab);
char *my_strdup(char const *src);

//split
char **split(char *ch, char separator);
void free_tab(char **ch);

//file
int find_line(char *path, char *value, int field, char **data_stock);
int find_user_groups(char *path, char *value, int field, user_t *user);

//free
void free_data(data_t *all_data);

//args
int parse_args(char **argv, int argc, data_t *all_data);

//caller
void load_caller(data_t *all_data);

//password
void load_shadow(data_t *all_data);
void ask_password(data_t *all_data);

//sudoers
int is_in_sudoers(data_t *all_data);

//target
void auth(data_t *all_data);

//run
void run_command(data_t *all_data);

#endif
