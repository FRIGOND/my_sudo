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
