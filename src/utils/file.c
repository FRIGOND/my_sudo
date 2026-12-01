/*
** EPITECH PROJECT, 2026
** My_sudo
** File description:
** file
*/

#include "../../my.h"

static int field_matches(char *line, char *value,
    int field, char **data_stock)
{
    char **line_separated = split(line, ':');

    if (my_strcmp(line_separated[field], value) == 0){
        (*data_stock) = my_str_add_malloc_basereturn((*data_stock), line);
        free_tab(line_separated);
        return 1;
    }
    free_tab(line_separated);
    return 0;
}

int find_line(char *path, char *value, int field, char **data_stock)
{
    FILE *file = fopen(path, "r");
    char *line = NULL;
    size_t len = 0;

    if (file == NULL)
        return 84;
    while (getline(&line, &len, file) != -1) {
        if (field_matches(line, value, field, data_stock) == 1)
            break;
    }
    free(line);
    fclose(file);
    return 0;
}

static void remove_newline(char ***line, int i)
{
    for (int j = 0; (*line)[i][j] != '\0'; j++){
        if ((*line)[i][j] == '\n')
            (*line)[i][j] = '\0';
    }
}

static int is_in_member_list(char *user_list, char *value)
{
    char **line_separated = split(user_list, ',');

    for (int i = 0; line_separated[i] != NULL; i++){
        remove_newline(&line_separated, i);
        if (my_strcmp(line_separated[i], value) == 0){
            free_tab(line_separated);
            return 1;
        }
    }
    free_tab(line_separated);
    return 0;
}

static void add_to_tab(char ***tab, char *str)
{
    int i = 0;
    int len = tab_len((*tab));
    char **all_data;

    all_data = malloc(sizeof(char *) * (len + 1));
    for (; (*tab)[i] != NULL; i++){
        all_data[i] = my_strdup((*tab)[i]);
    }
    all_data[i] = my_strdup(str);
    all_data[i + 1] = NULL;
    free_tab((*tab));
    (*tab) = all_data;
}

static void add_group_if_member(char *line, char *value,
    int field, user_t *user)
{
    char **line_separated = split(line, ':');

    if (is_in_member_list(line_separated[field], value)){
        add_to_tab(&user->group_names, line_separated[0]);
        add_to_tab(&user->group_ids, line_separated[2]);
    }
    free_tab(line_separated);
}

int find_user_groups(char *path, char *value, int field, user_t *user)
{
    FILE *file = fopen(path, "r");
    char *line = NULL;
    size_t len = 0;

    if (file == NULL)
        return 84;
    while (getline(&line, &len, file) != -1) {
        add_group_if_member(line, value, field, user);
    }
    free(line);
    fclose(file);
    return 0;
}
