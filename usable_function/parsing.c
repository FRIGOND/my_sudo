/*
** EPITECH PROJECT, 2026
** My_sudo
** File description:
** parsing
*/

#include "../my.h"

static int cmt_separator(char *ch, char separator)
{
    int compteur = 0;

    for (int i = 0; ch[i] != '\0'; i++){
        if ((ch[i] == separator) || (ch[i] == '\t'))
            compteur++;
    }
    return compteur;
}

static void final_ch_alloc(char **alloc, char *ch, char separator)
{
    int i_final = 0;
    int nbcarac = 0;

    for (int i = 0; ch[i] != '\0'; i++){
        if ((ch[i] == separator) || (ch[i] == '\t')){
            alloc[i_final] = malloc(sizeof(char) * (nbcarac + 1));
            i_final++;
            nbcarac = 0;
            continue;
        }
        nbcarac++;
    }
    alloc[i_final] = malloc(sizeof(char) * (nbcarac + 1));
}

char **split(char *ch, char separator)
{
    char **final_ch = malloc(sizeof(char*) *
        (cmt_separator(ch, separator) + 2));
    int i_final = 0;
    int i_in_final = 0;

    final_ch_alloc(final_ch, ch, separator);
    for (int i = 0; ch[i] != '\0'; i++){
        if ((ch[i] == separator) || (ch[i] == '\t')){
            final_ch[i_final][i_in_final] = '\0';
            i_final++;
            i_in_final = 0;
            continue;
        }
        final_ch[i_final][i_in_final] = ch[i];
        i_in_final++;
    }
    final_ch[i_final][i_in_final] = '\0';
    final_ch[cmt_separator(ch, separator) + 1] = NULL;
    return final_ch;
}

void free_ch_split(char **ch)
{
    for (int i = 0; ch[i] != NULL; i++){
        free(ch[i]);
    }
    free(ch);
}
