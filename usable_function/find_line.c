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

static void check_group(char *line, char *data_search,
    int where_data, char ***data_stock)
{
    int i = 0;
    char **line_separated = split(line, ':');
    int len = tab_len((*data_stock));
    char **all_data;

    if (have_user(line_separated[where_data], data_search)){
        all_data = malloc(sizeof(char *) * (len + 1));
        for (i = 0; (*data_stock)[i] != NULL; i++){
            all_data[i] = my_strdup((*data_stock)[i]);
        }
        all_data[i] = my_strdup(line_separated[0]);
        all_data[i + 1] = NULL;
        free_ch_split((*data_stock));
        (*data_stock) = all_data;
    }
    free_ch_split(line_separated);
}

int find_group(char *path, char *data_search,
    int where_data, char ***data_stock)
{
    FILE *file_data = fopen(path, "r");
    char *line = NULL;
    size_t len = 0;

    if (file_data == NULL)
        return 84;
    while (getline(&line, &len, file_data) != -1) {
        check_group(line, data_search, where_data, data_stock);
    }
    free(line);
    fclose(file_data);
    return 0;
}
