/*
** EPITECH PROJECT, 2026
** My_sudo
** File description:
** execute
*/

#include "../my.h"

void execute(data_t *all_data)
{
    char **command = split(all_data->command, ' ');

    if (execvp(command[0], command) == -1){
        write(2, "Command error\n", 14);
        free_use(all_data);
        free_ch_split(command);
        exit(84);
    }
    free_ch_split(command);
}
