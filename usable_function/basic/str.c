/*
** EPITECH PROJECT, 2026
** My_sudo
** File description:
** basic_func str
*/

#include "../../my.h"

int my_strlen(char const *str)
{
    int i = 0;

    if (str == NULL)
        return 0;
    while (str[i] != '\0') {
        i++;
    }
    return i;
}

int my_strcmp(char const *s1, char const *s2)
{
    int i = 0;
    int checker = 0;

    while ((checker == 0) && (s1[i] != '\0' || s2[i] != '\0')){
        if (s1[i] != s2[i]){
            checker = 1;
            break;
        }
        i++;
    }
    if (checker == 0){
        return 0;
    } else {
        return (s1[i] - s2[i]);
    }
}

int my_strncmp(char const *s1, char const *s2, int n)
{
    int i = 0;
    int checker = 0;

    while ((checker == 0) && (i < n) && (s1[i] != '\0' || s2[i] != '\0')){
        if (s1[i] != s2[i]){
            checker = 1;
            break;
        }
        i++;
    }
    if (checker == 0){
        return 0;
    } else {
        return (s1[i] - s2[i]);
    }
}

static char *str_add_null(int len_add, char *str_to_add)
{
    char *final = malloc(sizeof(char) * (len_add + 1));

    for (int i = 0; str_to_add[i] != '\0'; i++){
        final[i] = str_to_add[i];
    }
    final[len_add] = '\0';
    return final;
}

char *my_str_add_malloc_basereturn(char *str_base, char *str_to_add)
{
    char *final;
    int isave = 0;

    if (str_base == NULL)
        return str_add_null(my_strlen(str_to_add), str_to_add);
    final = malloc(sizeof(char) *
        (my_strlen(str_to_add) + my_strlen(str_base) + 2));
    while (str_base[isave] != '\0'){
        final[isave] = str_base[isave];
        isave++;
    }
    final[isave] = ' ';
    isave++;
    for (int i = 0; str_to_add[i] != '\0'; i++){
        final[isave] = str_to_add[i];
        isave++;
    }
    final[isave] = '\0';
    free(str_base);
    return final;
}

static int cmt_char_nb(int nb)
{
    int i = 1;

    while (nb >= 10 || nb <= -10){
        i++;
        nb /= 10;
    }
    return i;
}

char *my_nbr_to_str(int nb)
{
    int nb_carac = cmt_char_nb(nb);
    char *nb_str = malloc(sizeof(char) * (nb_carac + 1));

    nb_str[nb_carac] = '\0';
    if (nb == 0){
        nb_str[0] = '0';
        return nb_str;
    }
    while (nb > 0){
        nb_carac--;
        nb_str[nb_carac] = (nb % 10) + '0';
        nb /= 10;
    }
    return nb_str;
}

