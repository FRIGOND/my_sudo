/*
** EPITECH PROJECT, 2026
** My_sudo
** File description:
** password
*/

#include "../my.h"

void load_shadow(data_t *all_data)
{
    find_line("/etc/shadow", all_data->caller.name, 0,
        &all_data->shadow.line);
    if (all_data->shadow.line == NULL){
        write(2, "User not find in shadow\n", 24);
        free_data(all_data);
        exit(84);
    }
    all_data->shadow.line_separated = split(all_data->shadow.line, ':');
}

static int check_password(char *password_send, data_t *all_data)
{
    char *hashed = crypt(password_send, all_data->shadow.line_separated[1]);

    if (hashed == NULL)
        return 0;
    if (my_strcmp(hashed, all_data->shadow.line_separated[1]) == 0)
        return 1;
    else
        return 0;
}

static void print_bad_attempt(int i)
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
    my_putstr(all_data->caller.name);
    my_putstr(": ");
}

void ask_password(data_t *all_data)
{
    char buffer[1024];
    int len;

    for (int i = 0; i < 3; i++){
        print_ask_pass(all_data);
        len = read(0, buffer, 1024);
        if (len <= 0){
            print_bad_attempt(i);
            continue;
        }
        buffer[len - 1] = '\0';
        if (check_password(buffer, all_data) == 1)
            return;
        else {
            print_bad_attempt(i);
        }
    }
    free_data(all_data);
    exit(84);
}
