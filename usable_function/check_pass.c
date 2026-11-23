/*
** EPITECH PROJECT, 2026
** My_sudo
** File description:
** check_pass
*/

#include "my.h"

int check_password(const char *password_hash)
{
    
}

void ask_pass(data_t *all_data)
{
    char buffer[1024];
    int len;

    my_putstr("[my_sudo] password for ");
    my_putstr(all_data->user.name);
    my_putstr(": ");
    len = read(0, buffer, 1024);
}
