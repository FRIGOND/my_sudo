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

typedef struct user_t {
    uid_t uid;
    gid_t guid;
    char *uid_str;
    char *line;
    char **line_separated;
    char *name;
    char **list_group;
    char **list_gid;
} user_t;

typedef struct shadow_line_t {
    char *line;
    char **line_separated;
} shadow_line_t;

typedef struct data_t {
    char *who_name;
    char *who_group;
    char **command;
    user_t user_passwd;
    user_t new_user_passwd;
    shadow_line_t shadow;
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

//free
void free_use(data_t *all_data);

//starter
int set_info(char **argv, int argc, data_t *all_data);
void set_line_perm(data_t *all_data);

//recup_data
char **split(char *ch, char separator);
void free_ch_split(char **ch);
int find_info(char *path, char *data_search, int where_data, char **data_stock);
int find_group(char *path, char *data_search,
    int where_data, user_t *all_data);

//password
void ask_pass(data_t *all_data);

//check_perm user
int have_perm(data_t *all_data);

//auth
void auth(data_t *all_data);

//execute
void execute(data_t *all_data);

#endif
