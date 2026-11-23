/*
** EPITECH PROJECT, 2026
** My_sudo
** File description:
** verif
*/

#include "my.h"

static void print_help(void)
{
    my_putstr("usage: ./my_sudo -h\n");
    my_putstr("usage: ./my_sudo [-ug] [command [args ...]]");
    exit(0);
}

int verif_start(char **argv, int argc)
{
    if (argc == 1)
        return 84;
    if (my_strcmp(argv[1], "-h"))
        print_help();
    if (my_strcmp(argv[1], "-u") || my_strcmp(argv[1], "-g") && argc < 4)
        return 84;
    if (argv[1][0] == '-')
        return 84;
    return 0;
}

void set_info(char **argv, int argc, data_t *all_data)
{
}
