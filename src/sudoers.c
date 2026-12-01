/*
** EPITECH PROJECT, 2026
** My_sudo
** File description:
** sudoers
*/

#include "../my.h"

static int match_group_name(char **fields, data_t *all_data)
{
    for (int i = 0; all_data->caller.group_names[i] != NULL; i++){
        if (my_strcmp((fields[0] + 1),
                all_data->caller.group_names[i]) == 0){
            free_tab(fields);
            return 1;
        }
    }
    return 0;
}

static int match_group_gid(char **fields, data_t *all_data)
{
    for (int i = 0; all_data->caller.group_ids[i] != NULL; i++){
        if (my_strcmp((fields[0] + 2),
                all_data->caller.group_ids[i]) == 0){
            free_tab(fields);
            return 1;
        }
    }
    return 0;
}

static int match_group(char **fields, data_t *all_data)
{
    if (fields[0][0] == '%' && fields[0][1] != '#'){
        if (match_group_name(fields, all_data) == 1)
            return 1;
    }
    if (fields[0][0] == '%' && fields[0][1] == '#'){
        if (match_group_gid(fields, all_data) == 1)
            return 1;
    }
    return 0;
}

static int match_sudoers_line(char *line, data_t *all_data)
{
    char **fields = split(line, ' ');

    if (match_group(fields, all_data) == 1)
        return 1;
    if (fields[0][0] == '#'){
        if (my_strcmp(fields[0] + 1, all_data->caller.uid_str) == 0){
            free_tab(fields);
            return 1;
        }
    }
    if (my_strcmp(fields[0], all_data->caller.name) == 0){
        free_tab(fields);
        return 1;
    }
    free_tab(fields);
    return 0;
}

int is_in_sudoers(data_t *all_data)
{
    FILE *file = fopen("/etc/sudoers", "r");
    char *line = NULL;
    size_t len = 0;
    int found = 0;

    if (file == NULL)
        return 84;
    while (getline(&line, &len, file) != -1) {
        found = match_sudoers_line(line, all_data);
        if (found == 1)
            break;
    }
    free(line);
    fclose(file);
    return found;
}
