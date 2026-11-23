/*
** EPITECH PROJECT, 2026
** My_sudo
** File description:
** main
*/

#include "my.h"

void my_exec(char *arg0, char *arg1)
{
    char **argv = {arg0, arg1, NULL};
    my_putstr("Executing: ");
    my_putstr(arg0);
    my_putstr("Executing: ");
    my_putstr(arg1);
    //appeler exec
}

int main(char **argv, int argc)
{
    data_t all_data = {0};

    if (verif_start(argv, argc) == 84){
        write(2, "Bad syntax, use -h for know how work the command.\n", 12);
        return 84;
    }
    set_info(argc, argc, &all_data);
    return 0;
}
