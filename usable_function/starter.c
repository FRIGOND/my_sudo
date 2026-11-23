/*
** EPITECH PROJECT, 2026
** My_sudo
** File description:
** verif
*/

#include "../my.h"

static void print_help(void)
{
    my_putstr("usage: ./my_sudo -h\n");
    my_putstr("usage: ./my_sudo [-ug] [command [args ...]]\n");
    exit(0);
}

int verif_start(char **argv, int argc)
{
    if (argc == 1)
        return 84;
    if (my_strcmp(argv[1], "-h") == 0)
        print_help();
    if ((my_strcmp(argv[1], "-u") == 0 ||
            my_strcmp(argv[1], "-g") == 0) && argc >= 4)
        return 0;
    if (argv[1][0] == '-')
        return 84;
    return 0;
}

void set_info(char **argv, int argc, data_t *all_data)
{
    if (argc == 2){
        all_data->command =
            my_str_add_malloc_basereturn(all_data->command, argv[1]);
        return;
    }
    if (argv[1][0] == '-'){
        if (argv[1][1] == 'u'){
            all_data->who = USER;
            all_data->who_name = argv[2];
        }
        if (argv[1][1] == 'g'){
            all_data->who = GROUP;
            all_data->who_name = argv[2];
        }
    }
    for (int i = 3; argv[i] != NULL; i++){
        all_data->command =
            my_str_add_malloc_basereturn(all_data->command, argv[i]);
    }
}
