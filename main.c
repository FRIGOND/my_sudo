/*
** EPITECH PROJECT, 2026
** My_sudo
** File description:
** main
*/

#include "my.h"

int main(int argc, char **argv)
{
    data_t all_data = {0};

    all_data.target.name = "root";
    if ((argc == 1) || (parse_args(argv, argc, &all_data) == 84)){
        write(2, "usage: ./my_sudo -h\n", 20);
        return 84;
    }
    load_shadow(&all_data);
    if (all_data.caller.uid != 0){
        ask_password(&all_data);
    }
    auth(&all_data);
    run_command(&all_data);
    free_data(&all_data);
    return 0;
}
