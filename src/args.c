/*
** EPITECH PROJECT, 2026
** My_sudo
** File description:
** args
*/

#include "../my.h"

static void print_help(void)
{
    my_putstr("usage: ./my_sudo -h\n");
    my_putstr("usage: ./my_sudo [-ug] [command [args ...]]\n");
    exit(0);
}

static void create_command(int *i, char **argv,
    int argc, data_t *all_data)
{
    int i_command = 0;

    all_data->command = malloc(sizeof(char*) * ((argc - (*i)) + 1));
    all_data->command[argc - (*i)] = NULL;
    for (; *i < argc; (*i)++){
        all_data->command[i_command] = argv[*i];
        i_command++;
    }
}

static int parse_one_arg(int *i, char **argv,
    int argc, data_t *all_data)
{
    if (argv[*i][0] == '-'){
        if (argv[*i][1] == 'u' && argv[*i][2] == '\0' && ((*i + 2) < argc)){
            all_data->target.name = argv[*i + 1];
            (*i)++;
            return 0;
        }
        if (argv[*i][1] == 'g' && argv[*i][2] == '\0' && ((*i + 2) < argc)){
            all_data->group_opt = argv[*i + 1];
            (*i)++;
            return 0;
        }
        return 84;
    }
    create_command(i, argv, argc, all_data);
    return 0;
}

int parse_args(char **argv, int argc, data_t *all_data)
{
    if (argc == 2 && (my_strcmp(argv[1], "-h") == 0))
        print_help();
    for (int i = 1; i < argc; i++){
        if (parse_one_arg(&i, argv, argc, all_data) == 84)
            return 84;
    }
    load_caller(all_data);
    return 0;
}
