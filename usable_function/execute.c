/*
** EPITECH PROJECT, 2026
** My_sudo
** File description:
** execute
*/

#include "../my.h"

void execute(data_t *all_data)
{
    if (execvp(all_data->command[0], all_data->command) == -1){
        write(2, "Command error\n", 14);
        free_use(all_data);
        exit(84);
    }
}
