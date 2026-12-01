/*
** EPITECH PROJECT, 2026
** My_sudo
** File description:
** target
*/

#include "../my.h"

static void load_target(data_t *all_data)
{
    find_line("/etc/passwd", all_data->target.name, 0,
        &all_data->target.passwd_line);
    if (all_data->target.passwd_line == NULL){
        write(2, "User not find in passwd\n", 24);
        free_data(all_data);
        exit(84);
    }
    all_data->target.passwd_line_separate =
        split(all_data->target.passwd_line, ':');
    all_data->target.gid =
        my_getnbr(all_data->target.passwd_line_separate[3]);
    all_data->target.uid =
        my_getnbr(all_data->target.passwd_line_separate[2]);
}

static void apply_group_opt(data_t *all_data)
{
    char *group_line = NULL;
    char **group_line_separated;

    find_line("/etc/group", all_data->group_opt, 0, &group_line);
    if (group_line == NULL){
        write(2, "my_sudo group doesn't exist.\n", 29);
        free_data(all_data);
        exit(84);
    }
    group_line_separated = split(group_line, ':');
    all_data->target.gid = my_getnbr(group_line_separated[2]);
    free_tab(group_line_separated);
    free(group_line);
}

void auth(data_t *all_data)
{
    if (is_in_sudoers(all_data) != 1){
        write(2, all_data->caller.name,
            my_strlen(all_data->caller.name));
        write(2, " is not in the my_sudoers file.\n", 32);
        free_data(all_data);
        exit(84);
    }
    load_target(all_data);
    if (all_data->group_opt != NULL)
        apply_group_opt(all_data);
    if (setgid(all_data->target.gid) == -1)
        exit(84);
    if (setuid(all_data->target.uid) == -1)
        exit(84);
}
