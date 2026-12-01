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

int tab_len(char **tab)
{
    int nb = 0;

    if (tab == NULL)
        return 0;
    while (tab[nb] != NULL){
        nb++;
    }
    return (nb + 1);
}

char *my_strdup(char const *src)
{
    int longueur_src = my_strlen(src) + 1;
    char *copy = malloc(longueur_src * sizeof(char));
    int i = 0;

    while (src[i] != '\0'){
        copy[i] = src[i];
        i++;
    }
    copy[i] = '\0';
    return copy;
}
