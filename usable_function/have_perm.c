/*
** EPITECH PROJECT, 2026
** My_sudo
** File description:
** have_perm ?
*/

#include "../my.h"

static int checker_group_name(char **line_parsed, data_t *all_data)
{
    for (int i = 0; all_data->user_passwd.list_group[i] != NULL; i++){
        if (my_strcmp((line_parsed[0] + 1),
                all_data->user_passwd.list_group[i]) == 0){
            free_ch_split(line_parsed);
            return 1;
        }
    }
    return 0;
}

static int checker_group_id(char **line_parsed, data_t *all_data)
{
    for (int i = 0; all_data->user_passwd.list_gid[i] != NULL; i++){
        if (my_strcmp((line_parsed[0] + 2),
                all_data->user_passwd.list_gid[i]) == 0){
            free_ch_split(line_parsed);
            return 1;
        }
    }
    return 0;
}

static int checker_group(char **line_parsed, data_t *all_data)
{
    if (line_parsed[0][0] == '%' && line_parsed[0][1] != '#'){
        if (checker_group_name(line_parsed, all_data) == 1)
            return 1;
    }
    if (line_parsed[0][0] == '%' && line_parsed[0][1] == '#'){
        if (checker_group_id(line_parsed, all_data) == 1)
            return 1;
    }
    return 0;
}

int checker(char *line, data_t *all_data)
{
    char **line_parsed = split(line, ' ');

    if (checker_group(line_parsed, all_data) == 1)
        return 1;
    if (line_parsed[0][0] == '#'){
        if (my_strcmp(line_parsed[0] + 1, all_data->user_passwd.uid_str) == 0){
            free_ch_split(line_parsed);
            return 1;
        }
    }
    if (my_strcmp(line_parsed[0], all_data->user_passwd.name) == 0){
        free_ch_split(line_parsed);
        return 1;
    }
    free_ch_split(line_parsed);
    return 0;
}

int parcours_sudoers(data_t *all_data)
{
    FILE *file_data = fopen("/etc/sudoers", "r");
    char *line = NULL;
    size_t len = 0;
    int ok = 0;

    if (file_data == NULL)
        return 84;
    while (getline(&line, &len, file_data) != -1) {
        ok = checker(line, all_data);
        if (ok == 1)
            break;
    }
    free(line);
    fclose(file_data);
    return ok;
}

int have_perm(data_t *all_data)
{
    return parcours_sudoers(all_data);
}
