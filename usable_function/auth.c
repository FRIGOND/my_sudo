/*
** EPITECH PROJECT, 2026
** My_sudo
** File description:
** auth
*/

#include "../my.h"

static void user_set(data_t *all_data)
{
}

static void group_set(data_t *all_data)
{
}

void auth(data_t *all_data)
{
    user_set(all_data);
    if (all_data->who_group != NULL)
        group_set(all_data);
}
