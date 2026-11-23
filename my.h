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
    char *name;
} user_t;

typedef enum who_t {
    SUDO,
    USER,
    GROUP
} who_t;

typedef struct shadow_line_t {
    char *line;
    char **line_separated;
} shadow_line_t;

typedef struct data_t {
    who_t who;
    char *who_name;
    char *command;
    user_t user;
    shadow_line_t line;
} data_t;


//basic_function
void my_putstr(char const *str);
void my_putchar(char c);
int my_strcmp(char const *s1, char const *s2);
int my_strlen(char const *str);
char *my_str_add_malloc_basereturn(char *str_base, char *str_to_add);
int my_strncmp(char const *s1, char const *s2, int n);

//starter
int verif_start(char **argv, int argc);
void set_info(char **argv, int argc, data_t *all_data);

//recup_data
char **split(char *ch, char separator);
void free_ch_split(char **ch);
int find_info(char *path, char *user, data_t *all_data);

//password
void ask_pass(data_t *all_data);
int check_password(const char *password_hash);

//execute

#endif
