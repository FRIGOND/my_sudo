/*
** EPITECH PROJECT, 2026
** My_sudo
** File description:
** find_line
*/

#include "../my.h"

static int check_line(char *line, char *data_search,
    int where_data, char **data_stock)
{
    char **line_separated = split(line, ':');

    if (my_strcmp(line_separated[where_data], data_search) == 0){
        (*data_stock) = my_str_add_malloc_basereturn((*data_stock), line);
        free_ch_split(line_separated);
        return 0;
    }
    free_ch_split(line_separated);
    return 1;
}

int find_info(char *path, char *data_search, int where_data, char **data_stock)
{
    FILE *file_data = fopen(path, "r");
    char *line = NULL;
    size_t len = 0;

    if (file_data == NULL)
        return 84;
    while (getline(&line, &len, file_data) != -1) {
        if (check_line(line, data_search, where_data, data_stock) == 0)
            break;
    }
    free(line);
    fclose(file_data);
    return 0;
}

static void correc_return_line(char ***line, int i)
{
    for (int i2 = 0; (*line)[i][i2] != '\0'; i2++){
        if ((*line)[i][i2] == '\n')
            (*line)[i][i2] = '\0';
    }
}

static int have_user(char *user_list, char *data_search)
{
    char **line_separated = split(user_list, ',');

    for (int i = 0; line_separated[i] != NULL; i++){
        correc_return_line(&line_separated, i);
        if (my_strcmp(line_separated[i], data_search) == 0){
            free_ch_split(line_separated);
            return 1;
        }
    }
    free_ch_split(line_separated);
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
    free_ch_split((*tab));
    (*tab) = all_data;
}

static void check_group(char *line, char *data_search,
    int where_data, user_t *all_data)
{
    char **line_separated = split(line, ':');

    if (have_user(line_separated[where_data], data_search)){
        add_to_tab(&all_data->list_group, line_separated[0]);
        add_to_tab(&all_data->list_gid, line_separated[2]);
    }
    free_ch_split(line_separated);
}

int find_group(char *path, char *data_search,
    int where_data, user_t *all_data)
{
    FILE *file_data = fopen(path, "r");
    char *line = NULL;
    size_t len = 0;

    if (file_data == NULL)
        return 84;
    while (getline(&line, &len, file_data) != -1) {
        check_group(line, data_search, where_data, all_data);
    }
    free(line);
    fclose(file_data);
    return 0;
}
