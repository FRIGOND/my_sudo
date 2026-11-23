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

    if (verif_start(argv, argc) == 84){
        write(2, "Bad syntax, use -h for know how work the command.\n", 50);
        return 84;
    }
    set_info(argv, argc, &all_data);
    //recup info
    //demande mdp
    //execute
    return 0;
}
