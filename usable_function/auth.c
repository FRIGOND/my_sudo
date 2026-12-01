/*
** EPITECH PROJECT, 2026
** My_sudo
** File description:
** auth
*/

#include "../my.h"

static void user_set(data_t *all_data)
{
    find_info("/etc/passwd", all_data->new_user_passwd.name, 0,
        &all_data->new_user_passwd.line);
    if (all_data->new_user_passwd.line == NULL){
        write(2, "User not find in passwd\n", 24);
        free_use(all_data);
        exit(84);
    }
    all_data->new_user_passwd.line_separated =
        split(all_data->new_user_passwd.line, ':');
    all_data->new_user_passwd.guid =
        my_getnbr(all_data->new_user_passwd.line_separated[3]);
    all_data->new_user_passwd.uid =
        my_getnbr(all_data->new_user_passwd.line_separated[2]);
}

static void group_set(data_t *all_data)
{
    return;
}

void auth(data_t *all_data)
{
    if (have_perm(all_data) != 1){
        write(2, all_data->user_passwd.name,
            my_strlen(all_data->user_passwd.name));
        write(2, " is not in the my_sudoers file.\n", 32);
        free_use(all_data);
        exit(84);
    }
    user_set(all_data);
    //if (all_data->who_group != NULL)
        //group_set(all_data);
    if (setgid(all_data->new_user_passwd.guid) == -1)
        exit(84);
    if (setuid(all_data->new_user_passwd.uid) == -1)
        exit(84);
}
