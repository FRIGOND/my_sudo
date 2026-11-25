/*
** EPITECH PROJECT, 2026
** My_sudo
** File description:
** main
*/

#include "my.h"

void free_use(data_t *all_data)
{
    if (all_data->line.line != NULL)
        free(all_data->line.line);
    if (all_data->command != NULL)
        free(all_data->command);
    if (all_data->line.line_separated != NULL)
        free_ch_split(all_data->line.line_separated);
    if (all_data->user.line != NULL)
        free(all_data->user.line);
    if (all_data->user.line_separated != NULL)
        free_ch_split(all_data->user.line_separated);
    if (all_data->user.uid_str != NULL)
        free(all_data->user.uid_str);
}

void set_line_perm(data_t *all_data)
{
    find_info("/etc/shadow", all_data->user.name, 0, &all_data->line.line);
    if (all_data->line.line == NULL){
        write(2, "User not find in shadow\n", 24);
        free_use(all_data);
        exit(84);
    }
    all_data->line.line_separated = split(all_data->line.line, ':');
}

int main(int argc, char **argv)
{
    data_t all_data = {0};

    if ((argc == 1) || (set_info(argv, argc, &all_data) == 84)){
        write(2, "Bad syntax, use -h for know how work the command.\n", 50);
        return 84;
    }
    set_line_perm(&all_data);
    ask_pass(&all_data);
    my_putstr("execute");
    //execute
    free_use(&all_data);
    return 0;
}
