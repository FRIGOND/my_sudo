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

int main(void)
{
    return 0;
}
