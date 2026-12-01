/*
** EPITECH PROJECT, 2026
** My_sudo
** File description:
** main
*/

#include "my.h"

void free_use(data_t *all_data)
{
    if (all_data->shadow.line != NULL)
        free(all_data->shadow.line);
    if (all_data->command != NULL)
        free(all_data->command);
    if (all_data->shadow.line_separated != NULL)
        free_ch_split(all_data->shadow.line_separated);
    if (all_data->user_passwd.line != NULL)
        free(all_data->user_passwd.line);
    if (all_data->user_passwd.line_separated != NULL)
        free_ch_split(all_data->user_passwd.line_separated);
    if (all_data->user_passwd.uid_str != NULL)
        free(all_data->user_passwd.uid_str);
    if (all_data->new_user_passwd.line != NULL)
        free(all_data->new_user_passwd.line);
    if (all_data->new_user_passwd.line_separated != NULL)
        free_ch_split(all_data->new_user_passwd.line_separated);
    if (all_data->user_passwd.list_group != NULL)
        free_ch_split(all_data->user_passwd.list_group);
    if (all_data->user_passwd.list_gid != NULL)
        free_ch_split(all_data->user_passwd.list_gid);
}

int main(int argc, char **argv)
{
    data_t all_data = {0};

    all_data.new_user_passwd.name = "root";
    if ((argc == 1) || (set_info(argv, argc, &all_data) == 84)){
        write(2, "usage: ./my_sudo -h\n", 20);
        return 84;
    }
    set_line_perm(&all_data);
    if (all_data.user_passwd.uid != 0){
        ask_pass(&all_data);
    }
    auth(&all_data);
    execute(&all_data);
    free_use(&all_data);
    return 0;
}
