/*
** EPITECH PROJECT, 2026
** My_sudo
** File description:
** basic_func str
*/

#include "../../my.h"

int my_getnbr(char *nb_str)
{
    int nb = 0;

    for (int i = 0; nb_str[i] != '\0' && nb_str[i] != '\n'; i++){
        nb *= 10;
        nb += nb_str[i] - '0';
    }
    return nb;
}
