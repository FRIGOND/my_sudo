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

//basic_function
void my_putstr(char const *str);
void my_putchar(char c);

char **split(char *ch, char separator);
void free_ch_split(char **ch);

int find_line(char *path);
int check_password(const char *password_hash);

#endif
