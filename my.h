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
    int nom;
    int uid;
    int gid;
    int home;
    int shell;
} user_t;

typedef enum who_t {
    SUDO,
    USER,
    GROUP
} who_t;

typedef struct data_t {
    who_t who;
    char *command;
} data_t;


//basic_function
void my_putstr(char const *str);
void my_putchar(char c);
int my_strcmp(char const *s1, char const *s2);

//starter
int verif_start(char **argv, int argc);
void set_info(char **argv, int argc, data_t *all_data);

char **split(char *ch, char separator);
void free_ch_split(char **ch);
int find_line(char *path);
int check_password(const char *password_hash);

#endif
