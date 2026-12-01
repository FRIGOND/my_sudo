/*
** EPITECH PROJECT, 2026
** My_sudo
** File description:
** caller
*/

#include "../my.h"

static void load_caller_passwd(data_t *all_data)
{
    all_data->caller.uid_str = my_nbr_to_str(all_data->caller.uid);
    find_line("/etc/passwd", all_data->caller.uid_str, 2,
        &all_data->caller.passwd_line);
    if (all_data->caller.passwd_line == NULL){
        write(2, "User not find in passwd\n", 24);
        free_data(all_data);
        exit(84);
    }
    all_data->caller.passwd_line_separate =
        split(all_data->caller.passwd_line, ':');
}

static void add_primary_group(data_t *all_data)
{
    char *line = NULL;
    char **line_separated;
    char *gid_str = my_nbr_to_str(all_data->caller.gid);

    all_data->caller.group_names = malloc(sizeof(char *) * 2);
    all_data->caller.group_ids = malloc(sizeof(char *) * 2);
    all_data->caller.group_names[1] = NULL;
    all_data->caller.group_ids[1] = NULL;
    find_line("/etc/group", gid_str, 2, &line);
    line_separated = split(line, ':');
    all_data->caller.group_names[0] = my_strdup(line_separated[0]);
    all_data->caller.group_ids[0] = my_strdup(gid_str);
    free_tab(line_separated);
    free(gid_str);
    free(line);
}

void load_caller(data_t *all_data)
{
    all_data->caller.uid = getuid();
    all_data->caller.gid = getgid();
    load_caller_passwd(all_data);
    all_data->caller.name = all_data->caller.passwd_line_separate[0];
    add_primary_group(all_data);
    find_user_groups("/etc/group", all_data->caller.name,
        3, &all_data->caller);
}
