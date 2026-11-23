/*
** EPITECH PROJECT, 2026
** My_sudo
** File description:
** main
*/

#include "my.h"

static void free_use(data_t *all_data)
{
    free(all_data->line.line);
    free(all_data->command);
    free_ch_split(all_data->line.line_separated);
}

void set_line_perm(data_t *all_data)
{
    find_info("/etc/shadow", "tristan", all_data); // plus tard vraie user saisi
    if (all_data->line.line == NULL){
        write(2, "User not find\n", 8);
        exit(84);
    }
    all_data->line.line_separated = split(all_data->line.line, ':');
}

int main(int argc, char **argv)
{
    data_t all_data = {0};

    if (verif_start(argv, argc) == 84){
        write(2, "Bad syntax, use -h for know how work the command.\n", 50);
        return 84;
    }
    set_info(argv, argc, &all_data);
    set_line_perm(&all_data);
    my_putstr(all_data.line.line_separated[1]);
    //demande mdp
    //execute
    free_use(&all_data);
    return 0;
}
