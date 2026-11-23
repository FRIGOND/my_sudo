/*
** EPITECH PROJECT, 2026
** My_sudo
** File description:
** find_line
*/

#include "../my.h"

int find_info(char *path, char *user, data_t *all_data)
{
    FILE *file_data = fopen(path, "r");
    char *line = NULL;
    size_t len = 0;

    if (file_data == NULL)
        return 84;
    while (getline(&line, &len, file_data) != -1) {
        if (my_strncmp(line, user, my_strlen(user)) == 0){
            all_data->line.line = 
                my_str_add_malloc_basereturn(all_data->line.line, line);
            break;
        }
    }
    free(line);
    fclose(file_data);
    return 0;
}
