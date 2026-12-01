/*
** EPITECH PROJECT, 2026
** My_sudo
** File description:
** check_pass
*/

#include "../my.h"

static int check_password(char *password_send, data_t *all_data)
{
    char *mdp_tester = crypt(password_send, all_data->shadow.line_separated[1]);

    if (mdp_tester == NULL)
        return 0;
    if (my_strcmp(mdp_tester, all_data->shadow.line_separated[1]) == 0)
        return 1;
    else
        return 0;
}

static void checker_bad_pass_attemp(int i)
{
    if (i == 2){
        write(2, "my_sudo: maximum 3 incorrect authentication attempts.\n", 55);
    } else {
        my_putstr("Sorry, try again.\n");
    }
}

static void print_ask_pass(data_t *all_data)
{
    my_putstr("[my_sudo] password for ");
    my_putstr(all_data->user_passwd.name);
    my_putstr(": ");
}

void ask_pass(data_t *all_data)
{
    char buffer[1024];
    int len;

    for (int i = 0; i < 3; i++){
        print_ask_pass(all_data);
        len = read(0, buffer, 1024);
        if (len <= 0){
            my_putstr("Sorry, try again.\n");
            continue;
        }
        buffer[len - 1] = '\0';
        if (check_password(buffer, all_data) == 1)
            return;
        else {
            checker_bad_pass_attemp(i);
        }
    }
    free_use(all_data);
    exit(84);
}
